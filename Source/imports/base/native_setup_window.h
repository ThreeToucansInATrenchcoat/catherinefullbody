// In-process Win32 installer. All artwork and backend code live in Catherine.exe.
#pragma once
// Windows COM declarations must precede GDI+ headers.
// clang-format off
#include <windows.h>
#include <objidl.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>
#include <gdiplus.h>
// clang-format on
#include <algorithm>
#include "../../platform/setup_languages.h"
#include <cmath>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
extern "C" {
void *catherine_setup_create(const wchar_t *, const wchar_t *,
                             void (*)(void *, const wchar_t *, const wchar_t *, double), void *);
void catherine_setup_destroy(void *);
void catherine_setup_cancel(void *);
wchar_t *catherine_setup_text(void *, int, int);
int catherine_setup_operation(void *, int, const wchar_t *);
int catherine_setup_translate(const unsigned char *, int, const unsigned char *, void **, int *, char **);
}
namespace catherine_setup_native {
constexpr UINT finished_message = WM_APP + 42;
constexpr UINT_PTR progress_timer = 2;
constexpr UINT_PTR update_reveal_timer = 3;
constexpr UINT_PTR update_error_timer = 4;
constexpr UINT update_reveal_delay_ms = 1000;
constexpr UINT update_error_delay_ms = 2500;
struct Window {
    HWND hwnd = nullptr, choices[2] = {}, paths[3] = {}, browse[3] = {}, action = nullptr, back = nullptr,
         languages[setup_language_count] = {}, log = nullptr, combo = nullptr, problems = nullptr, bar = nullptr;
    void *session = nullptr;
    std::thread worker;
    std::mutex mutex;
    std::wstring root, pack, stage, detail, error, selected;
    std::wstring pending_stage, pending_detail;
    double pending_fraction = 0;
    int language_back = 0;
    std::wstring selected_folder;
    int LanguageMask() const {
        int mask = 0;
        for (int i = 0; i < setup_language_count; ++i)
            if (SendMessageW(languages[i], BM_GETCHECK, 0, 0) == BST_CHECKED) mask |= 1 << i;
        return mask;
    }
    void SelectLanguages(int previous, std::wstring folder = {}) {
        language_back = previous;
        selected_folder = std::move(folder);
        if (Text(8).empty()) Begin(previous == 1 ? 6 : 5, selected_folder);
        else Show(8);
    }
    int page = 0, operation = 0, result = 2;
    bool busy = false, closing = false;
    bool update_rejected = false;
    bool updater = false;
    std::wstring current_version;
    bool progress_dirty = false;
    bool progress_indeterminate = false;
    int progress_position = 0;
    float scale = 1;
    bool highlighted[2] = {};
    int mouse_choice = -1;
    HFONT body = nullptr, title = nullptr, bold = nullptr;
    ULONG_PTR graphics_token = 0;
    std::unique_ptr<Gdiplus::Bitmap> paper, brush, logo;
    Window(std::wstring r, std::wstring p) : root(std::move(r)), pack(std::move(p)) {}
    ~Window() {
        if (worker.joinable())
            worker.join();
        if (session)
            catherine_setup_destroy(session);
        paper.reset();
        brush.reset();
        logo.reset();
        if (graphics_token)
            Gdiplus::GdiplusShutdown(graphics_token);
        for (auto f : {body, title, bold})
            if (f)
                DeleteObject(f);
    }
    static void Progress(void *user, const wchar_t *stage, const wchar_t *detail, double fraction) {
        auto *self = static_cast<Window *>(user);
        {
            std::lock_guard<std::mutex> guard(self->mutex);
            self->pending_stage = stage;
            self->pending_detail = detail;
            self->pending_fraction = fraction;
            self->progress_dirty = true;
        }
    }
    void FlushProgress() {
        double fraction;
        {
            std::lock_guard<std::mutex> guard(mutex);
            if (!progress_dirty) return;
            stage = pending_stage;
            detail = pending_detail;
            fraction = pending_fraction;
            progress_dirty = false;
        }
        int position = int(std::clamp(fraction, 0., 1.) * 1000);
        SetProgress(position, operation == 4 || fraction <= 0);
        // Progress changes only these text areas. Keep the header and controls intact.
        RECT instruction = R(36, 126, 828, 50);
        InvalidateRect(hwnd, &instruction, FALSE);
        if (page == 5) { RECT filename = R(36, 210, 828, 90); InvalidateRect(hwnd, &filename, FALSE); }
    }
    void SetProgress(int position, bool indeterminate) {
        bool changed = progress_position != position || progress_indeterminate != indeterminate;
        progress_position = std::clamp(position, 0, 1000);
        progress_indeterminate = indeterminate;
        if (SendMessageW(bar, PBM_GETPOS, 0, 0) != progress_position) SendMessageW(bar, PBM_SETPOS, progress_position, 0);
        if (changed) InvalidateRect(bar, nullptr, FALSE);
    }
    static LRESULT CALLBACK ProgressProc(HWND control, UINT message, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR data) {
        auto* self = reinterpret_cast<Window*>(data);
        if (message == WM_ERASEBKGND) return 1;
        if (message != WM_PAINT) return DefSubclassProc(control, message, w, l);
        PAINTSTRUCT paint; HDC target = BeginPaint(control, &paint);
        RECT rect; GetClientRect(control, &rect);
        HDC memory = CreateCompatibleDC(target); HBITMAP bitmap = CreateCompatibleBitmap(target, rect.right, rect.bottom);
        HGDIOBJ previous = SelectObject(memory, bitmap);
        HBRUSH track = CreateSolidBrush(RGB(215, 210, 212)), pink = CreateSolidBrush(RGB(245, 0, 116));
        FillRect(memory, &rect, track);
        RECT fill = rect;
        if (self->progress_indeterminate) {
            int band = std::max(self->S(32), int(rect.right / 5));
            int left = int((GetTickCount64() % 1600) * (rect.right + band) / 1600) - band;
            fill.left = std::max(0, left); fill.right = std::min(int(rect.right), left + band);
        } else fill.right = int(static_cast<long long>(rect.right) * self->progress_position / 1000);
        if (fill.right > fill.left) FillRect(memory, &fill, pink);
        BitBlt(target, 0, 0, rect.right, rect.bottom, memory, 0, 0, SRCCOPY);
        SelectObject(memory, previous); DeleteObject(bitmap); DeleteObject(track); DeleteObject(pink); DeleteDC(memory);
        EndPaint(control, &paint); return 0;
    }
    std::wstring Text(int field, int index = 0) {
        wchar_t *raw = catherine_setup_text(session, field, index);
        std::wstring text = raw ? raw : L"";
        CoTaskMemFree(raw);
        return text;
    }
    int S(float value) const { return int(std::lround(value * scale)); }
    RECT R(float x, float y, float w, float h) const { return {S(x), S(y), S(x + w), S(y + h)}; }
    static std::unique_ptr<Gdiplus::Bitmap> Art(int id) {
        auto mod = GetModuleHandleW(nullptr);
        auto res = FindResourceW(mod, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10));
        if (!res)
            return {};
        DWORD size = SizeofResource(mod, res);
        auto mem = GlobalAlloc(GMEM_MOVEABLE, size);
        if (!mem)
            return {};
        void *data = GlobalLock(mem);
        memcpy(data, LockResource(LoadResource(mod, res)), size);
        GlobalUnlock(mem);
        IStream *stream = nullptr;
        if (CreateStreamOnHGlobal(mem, TRUE, &stream) != S_OK) {
            GlobalFree(mem);
            return {};
        }
        auto loaded = std::unique_ptr<Gdiplus::Bitmap>(Gdiplus::Bitmap::FromStream(stream));
        std::unique_ptr<Gdiplus::Bitmap> copy;
        if (loaded && loaded->GetLastStatus() == Gdiplus::Ok)
            copy.reset(loaded->Clone(0, 0, loaded->GetWidth(), loaded->GetHeight(), PixelFormat32bppARGB));
        loaded.reset();
        stream->Release();
        return copy;
    }
    void Label(HDC dc, const std::wstring &text, RECT rect, HFONT font,
               UINT flags = DT_LEFT | DT_VCENTER | DT_SINGLELINE, COLORREF color = RGB(25, 23, 25)) {
        auto old = SelectObject(dc, font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, color);
        DrawTextW(dc, text.c_str(), int(text.size()), &rect, flags | DT_NOPREFIX);
        SelectObject(dc, old);
    }
    void Background(HDC dc, int offsetx = 0, int offsety = 0) {
        Gdiplus::Graphics g(dc);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        if (paper)
            g.DrawImage(paper.get(), -offsetx, -offsety, S(900), S(570));
        else {
            RECT r = {-offsetx, -offsety, S(900) - offsetx, S(570) - offsety};
            auto fill = CreateSolidBrush(RGB(250, 245, 240));
            FillRect(dc, &r, fill);
            DeleteObject(fill);
        }
    }
    bool UpdateAvailable() {
        return Text(1) == L"western" && Text(5) == L"ready" &&
               !(busy && (operation == 1 || operation == 2));
    }
    void Paint(HDC dc) {
        Background(dc);
        Gdiplus::Graphics g(dc);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        if (logo)
            g.DrawImage(logo.get(), S(36), S(30), S(100), S(76));
        Label(dc, updater ? L"Catherine Full Body Update" : L"Catherine Full Body Setup", R(154, 30, 710, 76), title);
        if (page == 8) {
            Label(dc, L"Optional languages", R(36, 122, 390, 34), bold);
            Label(dc, L"(Note: AI Translations, may be mistakes)", R(432, 122, 432, 34), body,
                  DT_RIGHT | DT_SINGLELINE | DT_VCENTER, RGB(185,0,75));
            Label(dc, L"Select the extra text languages you want to install.", R(36, 160, 828, 32), body);
            int count = 0;
            for (int mask = LanguageMask(); mask; mask >>= 1) count += mask & 1;
            Label(dc, std::to_wstring(count) + L" selected",
                  R(36, 462, 465, 28), body);
            Label(dc, L"Setup extracts selected packs and keeps Catherine-Languages.zip.",
                  R(36, 493, 465, 48), body, DT_LEFT | DT_WORDBREAK);
            return;
        }
        std::wstring prompt = page == 0 ? L"What game files do you have?" : stage;
        Label(dc, prompt, R(36, 126, 828, 50), body,
              page == 0 || !error.empty() ? DT_CENTER | DT_WORDBREAK : DT_LEFT | DT_WORDBREAK,
              error.empty() ? RGB(25, 23, 25) : RGB(195, 0, 45));
        if (page == 0) {
            Gdiplus::SolidBrush pink(Gdiplus::Color(255, 245, 0, 116));
            Gdiplus::PointF points[] = {{float(S(464)), float(S(199))},
                                        {float(S(451)), float(S(300))},
                                        {float(S(454)), float(S(293))},
                                        {float(S(436)), float(S(494))},
                                        {float(S(442)), float(S(356))}};
            g.FillPolygon(&pink, points, 5);
        }
        if (page == 1) {
            std::wstring labels[] = {L"1. Keys (" + Text(2) + L")", L"2. Base game", L"3. Update"};
            for (int i = 0; i < (UpdateAvailable() ? 3 : 2); i++)
                Label(dc, labels[i], R(36, 205 + i * 83, 172, 36), body);
            if (UpdateAvailable())
                Label(dc, update_rejected
                              ? L"This is the wrong update, if you click install now it will be ignored."
                              : L"This is optional, The game will work without it",
                      R(215, 414, 526, 68), body, DT_LEFT | DT_WORDBREAK,
                      update_rejected ? RGB(195, 0, 45) : RGB(25, 23, 25));
        }
        if (page == 2)
            Label(dc, L"Select the folder containing your extracted game files.", R(36, 198, 828, 60), body,
                  DT_LEFT | DT_WORDBREAK);
        if (page == 5 || page == 7)
            Label(dc, detail, R(36, 210, 828, 90), body, DT_LEFT | DT_WORDBREAK);
    }
    void DrawChoice(DRAWITEMSTRUCT *item, int index) {
        // Paint each state completely off-screen, then present it in one operation.
        HDC target_dc = item->hDC;
        HDC dc = CreateCompatibleDC(target_dc);
        HBITMAP buffer = CreateCompatibleBitmap(target_dc, item->rcItem.right, item->rcItem.bottom);
        HGDIOBJ previous = SelectObject(dc, buffer);
        RECT bounds;
        GetWindowRect(item->hwndItem, &bounds);
        POINT origin = {bounds.left, bounds.top};
        ScreenToClient(hwnd, &origin);
        Background(dc, origin.x, origin.y);
        bool active = highlighted[index];
        int w = item->rcItem.right, h = item->rcItem.bottom;
        float local = float(w) / scale;
        {
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        Gdiplus::Pen ink(Gdiplus::Color(255, 25, 23, 25), S(4));
        ink.SetLineJoin(Gdiplus::LineJoinRound);
        float x = w * .5f, y = float(S(16)), u = float(S(64));
        Gdiplus::GraphicsPath icon;
        if (index == 0) {
            Gdiplus::PointF p[] = {{x - u * .42f, y},
                                   {x + u * .22f, y},
                                   {x + u * .44f, y + u * .22f},
                                   {x + u * .44f, y + u},
                                   {x - u * .42f, y + u}};
            icon.AddPolygon(p, 5);
            g.DrawPath(&ink, &icon);
            for (int i = 0; i < 5; i++)
                g.DrawRectangle(&ink, x - u * .32f + u * i * .14f, y + u * .78f, u * .1f, u * .22f);
        } else {
            Gdiplus::PointF p[] = {{x - u * .65f, y + u * .9f},
                                   {x - u * .65f, y},
                                   {x - u * .27f, y},
                                   {x - u * .1f, y + u * .17f},
                                   {x + u * .58f, y + u * .17f},
                                   {x + u * .58f, y + u * .35f}};
            g.DrawLines(&ink, p, 6);
            Gdiplus::PointF p2[] = {{x - u * .65f, y + u * .9f},
                                    {x - u * .47f, y + u * .3f},
                                    {x + u * .75f, y + u * .3f},
                                    {x + u * .57f, y + u * .9f}};
            g.DrawPolygon(&ink, p2, 4);
        }
        Gdiplus::Rect box(S(8), S(123), w - S(16), S(64));
        if (brush) {
            Gdiplus::ColorMatrix grey = {{{.2126f,.2126f,.2126f,0,0}, {.7152f,.7152f,.7152f,0,0}, {.0722f,.0722f,.0722f,0,0}, {0,0,0,1,0}, {0,0,0,0,1}}};
            Gdiplus::ImageAttributes attrs;
            if (!active) attrs.SetColorMatrix(&grey);
            Gdiplus::Rect target(box.X - S(8), box.Y - S(5), box.Width + S(16), box.Height + S(10));
            g.DrawImage(brush.get(), target, 0, 130, 2172, 465, Gdiplus::UnitPixel, &attrs);
        }
        int c = 255;
        Label(dc, index == 0 ? L"NUP / XCI / NSPs" : L"Decrypted Files", R(8, 123, local - 16, 64), bold,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE, RGB(c, c, c));
        Label(dc,
              index == 0 ? L"XCI / NSPs require key files.\nYou must supply your own keys."
                         : L"Files must already be decrypted\nusing another tool.",
              R(8, 207, local - 16, 75), body, DT_CENTER | DT_WORDBREAK);
        // The brush is the only highlight; there is no rectangle or focus box.
        g.Flush(Gdiplus::FlushIntentionSync);
        }
        BitBlt(target_dc, 0, 0, item->rcItem.right, item->rcItem.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, previous);
        DeleteObject(buffer);
        DeleteDC(dc);
    }

    HWND Control(const wchar_t *cls, const wchar_t *text, DWORD style, int id) {
        auto h = CreateWindowExW(0, cls, text, WS_CHILD | WS_TABSTOP | WS_CLIPSIBLINGS | style, 0, 0, 0, 0, hwnd,
                                 (HMENU)(INT_PTR)id, GetModuleHandleW(nullptr), nullptr);
        SendMessageW(h, WM_SETFONT, (WPARAM)body, TRUE);
        return h;
    }
    void Place(HWND child, float x, float y, float w, float h, bool visible) {
        SetWindowPos(child, nullptr, S(x), S(y), S(w), S(h), SWP_NOZORDER | SWP_NOACTIVATE);
        ShowWindow(child, visible ? SW_SHOW : SW_HIDE);
    }
    void Show(int next) {
        page = next;
        error.clear();
        stage = page == 1   ? L"Select your keys and base game (a .nup needs no keys):"
                : page == 2 ? L"Select your extracted game files. The game version is detected automatically."
                : page == 3 ? L"Multiple game folders were found. Which one do you want to use?"
                : page == 4 ? L"The selected files are incomplete, invalid, or unreadable."
                            : stage;
        Layout();
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    void Layout() {
        for (int i = 0; i < 2; i++)
            Place(choices[i], 36 + i * 440, 185, 388, 315, page == 0);
        for (int i = 0; i < setup_language_count; ++i)
            Place(languages[i], 45 + (i%2)*425, 202 + (i/2)*49, 390, 38, page == 8);
        bool show_update = UpdateAvailable();
        for (int i = 0; i < 3; i++) {
            bool visible = page == 1 && (i < 2 || show_update);
            Place(paths[i], 215, 205 + i * 83, 526, 36, visible);
            Place(browse[i], 754, 205 + i * 83, 110, 36, visible);
        }
        Place(combo, 36, 209, 828, 240, page == 3);
        Place(problems, 36, 194, 828, 260, page == 4 || page == 6);
        Place(bar, 36, 335, 828, 25, page == 5);
        Place(action, page == 6 ? 526 : 704, 492, 160, 44, page == 1 || page == 2 || page == 3 || page == 5 || page == 6 || page == 7 || page == 8);
        Place(back, page == 4 || page == 6 ? 704 : 526, 492, 160, 44, (page >= 1 && page <= 4) || page == 6 || page == 8);
        Place(log, 526, 492, 160, 44, page == 4);
        SetWindowTextW(action, page == 7 ? L"Play Now" : updater && busy && operation == 8 ? L"Skip"
                               : page == 6 ? L"Yes" : page == 8 ? L"Install" : page == 1 ? (Text(8).empty() ? L"Install" : L"Next")
                               : page == 2 ? L"Open Folder"
                               : page == 3 ? L"Choose"
                                           : L"Cancel");
        SetWindowTextW(back, updater ? L"Skip" : L"Back");
        SetWindowTextW(log, L"Open Full Log");
        std::wstring state = Text(5);
        for (int i = 0; i < 3; i++)
            EnableWindow(browse[i],
                         !busy && (i < 2 || Text(1) == L"western"));
        EnableWindow(action, !busy || page == 5);
        if (page == 1)
            EnableWindow(action, !busy && state == L"ready");
        EnableWindow(back, !busy);
        EnableWindow(log, !busy);
    }
    void Begin(int op, std::wstring path) {
        if (busy)
            return;
        operation = op;
        if (op >= 1 && op <= 3)
            update_rejected = false;
        busy = true;
        error.clear();
        if (op == 4 || op >= 5)
            Show(5);
        else
            stage = L"Scanning selected file…";
        Layout();
        InvalidateRect(hwnd, nullptr, FALSE);
        SetProgress(0, true);
        SetTimer(hwnd, progress_timer, 50, nullptr);
        if (updater && op == 8)
            SetTimer(hwnd, update_reveal_timer, update_reveal_delay_ms, nullptr);
        int mask = LanguageMask();
        worker = std::thread([this, op, mask, path = std::move(path)] {
            int code = catherine_setup_operation(session, op, path.c_str());
            if (!code && (op == 5 || op == 6))
                code = catherine_setup_operation(session, 12, std::to_wstring(mask).c_str());
            PostMessageW(hwnd, finished_message, WPARAM(code), 0);
        });
    }
    std::wstring PickFile(int index) {
        wchar_t file[32768] = {};
        OPENFILENAMEW dialog = {sizeof(dialog)};
        dialog.hwndOwner = hwnd;
        dialog.lpstrFile = file;
        dialog.nMaxFile = 32768;
        dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
        dialog.lpstrFilter = index == 0   ? L"Key files (*.keys)\0*.keys\0All files\0*.*\0"
                             : index == 1 ? L"Game containers (*.nup;*.nsp;*.xci)\0*.nup;*.nsp;*.xci\0"
                                          : L"Update (*.nup;*.nsp)\0*.nup;*.nsp\0";
        auto name = L"Select your " + Text(2) + L" file";
        dialog.lpstrTitle = index == 0   ? name.c_str()
                            : index == 1 ? L"Select your Catherine Full Body base game"
                                         : L"Select Western update 1.0.1 or 1.0.1a";
        return GetOpenFileNameW(&dialog) ? file : L"";
    }
    std::wstring PickFolder() {
        IFileOpenDialog *dialog = nullptr;
        std::wstring path;
        if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(&dialog)))) {
            DWORD flags = 0;
            dialog->GetOptions(&flags);
            dialog->SetOptions(flags | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
            dialog->SetTitle(L"Select your extracted game files");
            if (SUCCEEDED(dialog->Show(hwnd))) {
                IShellItem *item = nullptr;
                if (SUCCEEDED(dialog->GetResult(&item))) {
                    PWSTR text = nullptr;
                    if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &text))) {
                        path = text;
                        CoTaskMemFree(text);
                    }
                    item->Release();
                }
            }
            dialog->Release();
        }
        return path;
    }
    void Cancel() {
        if (busy) {
            closing = true;
            catherine_setup_cancel(session);
            // Skip (or closing) a metadata check must never reveal a late offer.
            if (updater && operation == 8) {
                KillTimer(hwnd, update_reveal_timer);
                ShowWindow(hwnd, SW_HIDE);
            }
            EnableWindow(action, FALSE);
            stage = L"Cancelling…";
            InvalidateRect(hwnd, nullptr, FALSE);
        } else {
            result = updater ? 3 : 2;
            DestroyWindow(hwnd);
        }
    }
    void RefreshChoices() {
        for (int i = 0; i < 2; ++i) {
            bool focus = GetFocus() == choices[i] && !(SendMessageW(choices[i], WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS);
            bool active = mouse_choice == i || (mouse_choice < 0 && focus);
            if (highlighted[i] != active) { highlighted[i] = active; InvalidateRect(choices[i], nullptr, FALSE); }
        }
    }
    static LRESULT CALLBACK ChoiceProc(HWND child, UINT message, WPARAM w, LPARAM l, UINT_PTR index, DWORD_PTR data) {
        auto* self = reinterpret_cast<Window*>(data);
        if (message == WM_ERASEBKGND) return 1;
        if (message == WM_MOUSEMOVE) {
            self->mouse_choice = int(index);
            TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, child, 0};
            TrackMouseEvent(&track);
            self->RefreshChoices();
        }
        if (message == WM_MOUSELEAVE && self->mouse_choice == int(index)) {
            self->mouse_choice = -1;
            self->RefreshChoices();
        }
        LRESULT result = DefSubclassProc(child, message, w, l);
        if (message == WM_SETFOCUS || message == WM_KILLFOCUS || message == WM_UPDATEUISTATE) self->RefreshChoices();
        return result;
    }
    void Finished(int code) {
        KillTimer(hwnd, update_reveal_timer);
        KillTimer(hwnd, progress_timer);
        FlushProgress();
        SetProgress(progress_position, false);
        if (worker.joinable())
            worker.join();
        busy = false;
        if (closing || (code == -2 && !(updater && operation == 8))) {
            result = updater ? 3 : 2;
            DestroyWindow(hwnd);
            return;
        }
        if (updater && operation == 8) {
            if (code == 0) { result = 3; DestroyWindow(hwnd); return; }
            if (code < 0) {
                Show(7);
                error = Text(0);
                if (error.empty()) error = L"GitHub could not be reached.";
                stage = L"Could not check for updates.";
                detail = error +
                         std::wstring(L"\nYour installed game will launch shortly.");
                SetTimer(hwnd, update_error_timer, update_error_delay_ms, nullptr);
            } else {
                Show(6);
                stage = L"Update to " + Text(6) + L"? Skip hides this version until the next release.";
                SetWindowTextW(problems, Text(7).c_str());
                SendMessageW(problems, EM_SETSEL, 0, 0);
            }
            ShowWindow(hwnd, SW_SHOW);
            UpdateWindow(hwnd);
            InvalidateRect(hwnd, nullptr, FALSE);
            return;
        }
        if (code < 0 && operation == 3 && UpdateAvailable()) {
            Show(1);
            update_rejected = true;
            InvalidateRect(hwnd, nullptr, FALSE);
            return;
        }
        if (code < 0) {
            error = Text(0);
            if (operation <= 3) {
                page = 1;
                stage = L"Error: " + error;
                if (Text(5).empty())
                    for (auto p : paths)
                        SetWindowTextW(p, L"");
            } else {
                page = 4;
                stage = error.find(L"language") != std::wstring::npos ? L"Language setup failed." : updater ? L"The update could not be installed. Your existing game is retained." : L"The selected files are incomplete, invalid, or unreadable.";
                SetWindowTextW(problems, error.c_str());
            }
            Layout();
            InvalidateRect(hwnd, nullptr, FALSE);
            return;
        }
        if (operation <= 3)
            Show(1);
        else if (operation == 4) {
            if (code == 0) {
                Show(4);
                error = Text(0);
                SetWindowTextW(problems, error.c_str());
            } else if (code == 1) {
                SelectLanguages(2, Text(3));
                return;
            } else {
                SendMessageW(combo, CB_RESETCONTENT, 0, 0);
                for (int i = 0; i < code; i++) {
                    auto label = Text(4, i);
                    SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)label.c_str());
                }
                SendMessageW(combo, CB_SETCURSEL, 0, 0);
                Show(3);
            }
        } else {
            result = 0;
            DestroyWindow(hwnd);
        }
    }
    static LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
        auto *self = (Window *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
        if (msg == WM_NCCREATE) {
            self = (Window *)((CREATESTRUCTW *)l)->lpCreateParams;
            self->hwnd = hwnd;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)self);
        }
        if (!self)
            return DefWindowProcW(hwnd, msg, w, l);
        switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT paint;
            HDC dc = BeginPaint(hwnd, &paint);
            HDC memory = CreateCompatibleDC(dc);
            auto bitmap = CreateCompatibleBitmap(dc, self->S(900), self->S(570));
            auto old = SelectObject(memory, bitmap);
            self->Paint(memory);
            BitBlt(dc, 0, 0, self->S(900), self->S(570), memory, 0, 0, SRCCOPY);
            SelectObject(memory, old);
            DeleteObject(bitmap);
            DeleteDC(memory);
            EndPaint(hwnd, &paint);
            return 0;
        }
        case WM_DRAWITEM: {
            auto *item = (DRAWITEMSTRUCT *)l;
            if (item->CtlID == 100 || item->CtlID == 101) {
                self->DrawChoice(item, int(item->CtlID) - 100);
                return TRUE;
            }
            break;
        }
        case WM_COMMAND: {
            int id = LOWORD(w);
            if (id >= 500 && id < 500 + setup_language_count) {
                RECT area = self->R(36, 462, 465, 28);
                InvalidateRect(hwnd, &area, FALSE);
                return 0;
            }
            if (id == 100) {
                self->Show(1);
                return 0;
            }
            if (id == 101) {
                self->Show(2);
                return 0;
            }
            if (id >= 300 && id < 303 && !self->busy) {
                auto file = self->PickFile(id - 300);
                if (!file.empty()) {
                    SetWindowTextW(self->paths[id - 300], file.c_str());
                    if (id == 300) // New keys start over with the base game.
                        for (int i = 1; i < 3; i++) SetWindowTextW(self->paths[i], L"");
                    self->Begin(id - 299, file);
                }
                return 0;
            }
            if (id == 401 && !self->busy) {
                if (self->updater) {
                    if (self->page == 6 && catherine_setup_operation(self->session, 11, L"") != 0)
                        MessageBoxW(hwnd,L"Could not save your choice. This update may appear again.",L"Catherine Full Body Update",MB_OK|MB_ICONWARNING);
                    self->result = 3; DestroyWindow(hwnd); return 0;
                }
                self->Show(self->page == 8 ? self->language_back : self->page == 3 || self->page == 4 ? 2 : 0);
                return 0;
            }
            if (id == 402) {
                auto report = self->root + L"\\assets-setup-report.txt";
                ShellExecuteW(hwnd, L"open", report.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                return 0;
            }
            if (id == 400) {
                if (self->page == 6)
                    self->Begin(9, L"");
                else if (self->page == 1)
                    self->SelectLanguages(1);
                else if (self->page == 8)
                    self->Begin(self->language_back == 1 ? 6 : 5, self->selected_folder);
                else if (self->page == 2) {
                    auto folder = self->PickFolder();
                    if (!folder.empty())
                        self->Begin(4, folder);
                } else if (self->page == 3) {
                    int index = int(SendMessageW(self->combo, CB_GETCURSEL, 0, 0));
                    if (index >= 0)
                        self->SelectLanguages(3, self->Text(3, index));
                } else
                    self->Cancel();
                return 0;
            }
            if (id == IDCANCEL) {
                self->Cancel();
                return 0;
            }
            break;
        }
        case WM_TIMER:
            if (w == progress_timer) { self->FlushProgress(); if(self->progress_indeterminate) InvalidateRect(self->bar, nullptr, FALSE); return 0; }
            if (w == update_reveal_timer) {
                KillTimer(hwnd, update_reveal_timer);
                if (self->updater && self->busy && self->operation == 8 && !self->closing) {
                    ShowWindow(hwnd, SW_SHOW);
                    UpdateWindow(hwnd);
                }
                return 0;
            }
            if (w == update_error_timer) {
                KillTimer(hwnd, update_error_timer);
                self->Cancel();
                return 0;
            }
            break;
        case finished_message:
            self->Finished(int(w));
            return 0;
        case WM_CLOSE:
            self->Cancel();
            return 0;
        case WM_DESTROY:
            self->hwnd = nullptr;
            return 0;
        }
        return DefWindowProcW(hwnd, msg, w, l);
    }
    int Run() {
        INITCOMMONCONTROLSEX controls = {sizeof(controls), ICC_PROGRESS_CLASS};
        if (!InitCommonControlsEx(&controls)) return 1;
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        Gdiplus::GdiplusStartupInput startup;
        if (Gdiplus::GdiplusStartup(&graphics_token, &startup, nullptr) != Gdiplus::Ok)
            return 1;
        paper = Art(201);
        brush = Art(202);
        logo = Art(203);
        RECT available;
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &available, 0);
        scale = std::min(GetDpiForSystem() / 96.f, std::min((available.right - available.left - 20) / 900.f,
                                                            (available.bottom - available.top - 60) / 570.f));
        body =
            CreateFontW(-S(16), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        title =
            CreateFontW(-S(26), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        bold = CreateFontW(-S(22), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                           CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        session = catherine_setup_create(root.c_str(), pack.c_str(), Progress, this);
        if (!session)
            return 1;
        WNDCLASSW cls = {};
        cls.lpfnWndProc = Proc;
        cls.hInstance = GetModuleHandleW(nullptr);
        cls.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
        cls.hIcon = LoadIconW(cls.hInstance, MAKEINTRESOURCEW(101));
        cls.lpszClassName = L"CatherineNativeSetup";
        RegisterClassW(&cls);
        RECT size = R(0, 0, 900, 570);
        AdjustWindowRectEx(&size, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN, FALSE, 0);
        hwnd = CreateWindowExW(WS_EX_CONTROLPARENT, cls.lpszClassName,
                               updater ? L"Catherine Full Body Update" : L"Catherine Full Body Setup",
                               WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN,
                               (available.right + available.left - size.right + size.left) / 2,
                               (available.bottom + available.top - size.bottom + size.top) / 2,
                               size.right - size.left, size.bottom - size.top, nullptr, nullptr,
                               cls.hInstance, this);
        if (!hwnd)
            return 1;
        for (int i = 0; i < 2; i++) {
            choices[i] = Control(L"BUTTON", i ? L"Decrypted Files" : L"NUP / XCI / NSPs", BS_OWNERDRAW, 100 + i);
            SetWindowSubclass(choices[i], ChoiceProc, i, (DWORD_PTR)this);
        }
        for (int i = 0; i < 3; i++) {
            paths[i] = Control(L"EDIT", L"", ES_READONLY | ES_AUTOHSCROLL | WS_BORDER, 200 + i);
            browse[i] = Control(L"BUTTON", L"Browse…", BS_PUSHBUTTON, 300 + i);
        }
        for (int i = 0; i < setup_language_count; ++i)
            languages[i] = Control(L"BUTTON", setup_languages[i].label, BS_AUTOCHECKBOX, 500+i);
        action = Control(L"BUTTON", L"", BS_DEFPUSHBUTTON, 400);
        back = Control(L"BUTTON", L"Back", BS_PUSHBUTTON, 401);
        log = Control(L"BUTTON", L"Open Full Log", BS_PUSHBUTTON, 402);
        combo = Control(WC_COMBOBOXW, L"", CBS_DROPDOWNLIST | WS_VSCROLL, 403);
        SendMessageW(combo, CB_SETITEMHEIGHT, -1, S(28));
        problems =
            Control(L"EDIT", L"", ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL | WS_BORDER, 404);
        bar = Control(PROGRESS_CLASSW, L"", 0, 405);
        SendMessageW(bar, PBM_SETRANGE32, 0, 1000);
        SetWindowSubclass(bar, ProgressProc, 0, (DWORD_PTR)this);
        if (updater) { stage = L"Checking for updates..."; Show(5); } else Show(0);
        // Create the updater hidden. Fast checks go straight to the game or offer;
        // only checks still pending after one second show the progress screen.
        if (updater) Begin(8, current_version);
        else { ShowWindow(hwnd, SW_SHOW); UpdateWindow(hwnd); }
        MSG message;
        while (hwnd && GetMessageW(&message, nullptr, 0, 0) > 0) {
            if (message.message == WM_KEYDOWN && message.wParam == VK_ESCAPE) {
                if (!busy && page == 8) Show(language_back);
                else if (!busy && page == 1)
                    Show(0);
                else if (!busy && (page == 3 || page == 4))
                    Show(2);
                else
                    Cancel();
                continue;
            }
            if (!IsDialogMessageW(hwnd, &message)) {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
        if (worker.joinable())
            worker.join();
        CoUninitialize();
        return result;
    }
};
} // namespace catherine_setup_native
