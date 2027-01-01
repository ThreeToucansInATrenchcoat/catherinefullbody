#pragma once
// PS4 international list, in display order (one-based numbers).
// https://www.nextleveltrophies.com/Games/8754/Catherine-Full-Body/bootselectrics
// https://www.playstationtrophies.org/game/catherine-full-body-international/trophies/
static const struct { const char *name, *tier, *hint; int hidden; } trophies[] = {
    {"A Full-Bodied Wine Toast", "Platinum", "Earn the other 55 trophies.", 0}, // 1
    {"And So It Begins...", "Bronze", "Complete the first nightmare.", 0}, // 2
    {"On to the Next", "Bronze", "Get through the terrifying nightmare.", 1}, // 3
    {"Freedom!", "Bronze", "Discover what causes the nightmares.", 1}, // 4
    {"Angel of Love", "Silver", "Find true love after facing the trials.", 1}, // 5
    {"See You In My Dreams...", "Bronze", "Katherine ends the relationship.", 1}, // 6
    {"Fond Memories", "Bronze", "Make up with Katherine.", 1}, // 7
    {"Together Forever", "Bronze", "Have a wedding with Katherine.", 1}, // 8
    {"A Woman's Roar", "Bronze", "See Katherine's alternate finale.", 1}, // 9
    {"Goodbye, My Love", "Bronze", "Catherine ends the relationship.", 1}, // 10
    {"Can't Get Enough", "Bronze", "Make up with Catherine.", 1}, // 11
    {"A Dangerous Pair", "Bronze", "Commit to a future with Catherine.", 1}, // 12
    {"Time-Traveling Bride", "Bronze", "See Catherine's alternate finale.", 1}, // 13
    {"Until We Meet Again...", "Bronze", "See Rin leave on a new adventure.", 0}, // 14
    {"My Own Way", "Bronze", "Make up with Rin.", 1}, // 15
    {"A World for Two", "Bronze", "Finish Rin's true route.", 1}, // 16
    {"There's Always Tomorrow", "Bronze", "End the story single.", 1}, // 17
    {"This Road We Walk", "Bronze", "Choose freedom and set off alone.", 1}, // 18
    {"I've Seen It All", "Silver", "Discover all 13 endings.", 0}, // 19
    {"Flowers for a Journalist", "Bronze", "Save Justin.", 0}, // 20
    {"Superior Man", "Bronze", "Save Todd.", 0}, // 21
    {"A Young Man's Everything", "Bronze", "Save Archie.", 0}, // 22
    {"Love Story", "Bronze", "Save Daniel.", 0}, // 23
    {"Booze and Tears", "Bronze", "Save Morgan.", 0}, // 24
    {"Return of the Rockstar", "Bronze", "Save Roderick.", 0}, // 25
    {"An Oil Baron's Journey", "Bronze", "Save Abul.", 0}, // 26
    {"The Cheeky Lamb", "Bronze", "Look inside the confessional from the outside.", 1}, // 27
    {"Budding Shopper", "Bronze", "Buy your first item.", 0}, // 28
    {"Tonight's Song Is...", "Bronze", "Choose a track at the Stray Sheep jukebox.", 0}, // 29
    {"Use It or Lose It", "Bronze", "Golden Playhouse - activate an item.", 0}, // 30
    {"Peppy Stepper", "Bronze", "Golden Playhouse - build a 100-step combo.", 0}, // 31
    {"Saved by the Piano", "Bronze", "Golden Playhouse - hear Rin play while climbing.", 1}, // 32
    {"Slippin' Slidin'", "Bronze", "Golden Playhouse - slide onto five more ice blocks in one go.", 0}, // 33
    {"Slow and Steady", "Bronze", "Golden Playhouse - move a heavy block ten consecutive times.", 0}, // 34
    {"Indomitable Will", "Bronze", "Golden Playhouse - try twice in succession to shift a fixed block.", 0}, // 35
    {"Let's Try That Again", "Bronze", "Golden Playhouse - undo a move.", 0}, // 36
    {"The Last Stand", "Bronze", "Golden Playhouse - finish a stage without passing a checkpoint.", 1}, // 37
    {"No Time to be Dead", "Bronze", "Golden Playhouse - retry following a game over.", 1}, // 38
    {"Sake Connoisseur", "Bronze", "Complete the sake trivia collection.", 0}, // 39
    {"Beer Cicerone", "Bronze", "Complete the beer trivia collection.", 0}, // 40
    {"Cocktail Master", "Bronze", "Complete the cocktail trivia collection.", 0}, // 41
    {"Wine Sommelier", "Bronze", "Complete the wine trivia collection.", 0}, // 42
    {"Don't Drink Too Much, Okay?", "Bronze", "Order a refill at the bar.", 0}, // 43
    {"Squeaky Clean", "Bronze", "Use the restroom sink to freshen up.", 1}, // 44
    {"Life of the Party", "Bronze", "Turn back at the bar door.", 1}, // 45
    {"Fledgling Climber", "Bronze", "Babel - finish Altar.", 0}, // 46
    {"Great Climber", "Bronze", "Babel - finish Menhir.", 0}, // 47
    {"Expert Climber", "Bronze", "Babel - finish Obelisk.", 0}, // 48
    {"Legendary Climber", "Silver", "Babel - finish Axis Mundi.", 0}, // 49
    {"One Small Step for Man...", "Bronze", "Win a gold medal on Normal or Hard.", 0}, // 50
    {"Gold Rush", "Silver", "Collect gold on all ten stages in one style on Normal or Hard.", 1}, // 51
    {"This Is El Dorado!", "Gold", "Collect gold across every stage, difficulty and style.", 1}, // 52
    {"64 Nights of Hell", "Bronze", "Finish Rapunzel's 64th stage.", 0}, // 53
    {"From One Mystery to Another", "Bronze", "Solve Rapunzel's mystery.", 1}, // 54
    {"Mythical Prince", "Gold", "Listen to Rapunzel's lament.", 1}, // 55
    {"Persistence Conquers All Things", "Silver", "Hear the narrator's reflections.", 1}, // 56
};

enum { TROPHY_COUNT = sizeof trophies / sizeof trophies[0] };
typedef struct { unsigned current, goal; } TrophyProgress;

// Only use permanent, profile-wide evidence. Availability of a Babel stage
// does not establish completion. Never infer a particular ending from a slot.
static void trophy_evaluate(TrophyProgress *out, const unsigned char *record) {
    memset(out, 0, sizeof(TrophyProgress) * TROPHY_COUNT);
    unsigned endings = record[10] | ((record[11] & 31u) << 8);
    // story_day_09/10 pairs flags 0x950..0x95c with COMM 0x24.
    static const unsigned ids[] = {5,6,7,16,9,10,11,17,8,12,13,15,14};
    for (unsigned i=0;i<13;++i) {
        out[ids[i]].goal = 1;
        out[ids[i]].current = (endings >> i) & 1;
    }
    out[19-1].goal = 13;
    for (; endings; endings >>= 1) out[19-1].current += endings & 1;
    for (unsigned i=1;i<=4;++i) out[i].goal=1;
    out[50-1].goal=1;
    out[51-1].goal = 10;
    out[52-1].goal = 60;
    for (unsigned style = 0; style < 2; ++style) {
        unsigned qualified = 0;
        for (unsigned stage = 1; stage <= 10; ++stage) {
            const unsigned char *row = record + CATHERINE_MEDALS + style * 39 + stage;
            for (unsigned difficulty = 0; difficulty < 3; ++difficulty) {
                unsigned medal = row[13 * difficulty];
                if (medal >= 1 && medal <= 3) {
                    if (stage==1) out[1].current=1;
                    if (stage==6) out[2].current=1;
                    if (stage==9) out[3].current=1;
                    if (stage==10) out[4].current=1;
                }
                if (medal == 3) ++out[52-1].current;
            }
            if (row[0] == 3 || row[13] == 3) ++qualified;
        }
        if (qualified) out[50-1].current = 1;
        if (qualified > out[51-1].current) out[51-1].current = qualified;
    }
    out[0].goal = TROPHY_COUNT - 1;
    for (unsigned i = 1; i < TROPHY_COUNT; ++i)
        if (out[i].goal && out[i].goal == out[i].current) ++out[0].current;
}

static int trophy_report(char *html, size_t capacity, const TrophyProgress *progress) {
    size_t used = 0;
#define TROPHY_APPEND(...) do { \
    int written = snprintf(html + used, capacity - used, __VA_ARGS__); \
    if (written < 0 || (size_t)written >= capacity - used) return 0; \
    used += (size_t)written; \
} while (0)
    TROPHY_APPEND("<!doctype html><html lang=en><meta charset=utf-8>"
        "<meta name=viewport content='width=device-width,initial-scale=1'>"
        "<title>Catherine: Full Body | Achievements</title><style>"
        "body{background:#160f19;color:#fff6eb;font:16px system-ui;margin:5vh auto;max-width:800px;padding:0 4vw}"
        "h1{font:italic bold clamp(36px,7vw,70px) Georgia;margin:0}"
        "header{color:#ff769c;font-weight:bold;letter-spacing:.15em}"
        "progress{width:100%%;accent-color:#fb427b}p{color:#dac7cf}"
        "article{display:grid;grid-template-columns:5em 1fr auto;gap:.6em;align-items:center;padding:1em 0;border-bottom:1px solid #533746}"
        "small{font-weight:bold}.Bronze{color:#dfaa89}.Silver{color:#ced7eb}.Gold{color:#ffd15e}.Platinum{color:#94eaff}"
        "span{color:#c9b6bf;font-size:.9em}.earned span{color:#8bead6}summary{cursor:pointer}em{display:block;color:#dac7cf;font:14px system-ui;margin-top:.3em}"
        "@media(max-width:520px){article{grid-template-columns:5em 1fr}span{grid-column:2}}"
        "</style><header>CATHERINE &middot; FULL BODY</header><h1>Achievements</h1>"
        "<p>%u of %u earned</p><progress value=%u max=%u></progress>"
        "<p>Local save progress. Refresh after playing. Select a hidden trophy to reveal its name. "
        "</p>",
        progress[0].current + (progress[0].current == progress[0].goal), (unsigned)TROPHY_COUNT,
        progress[0].current + (progress[0].current == progress[0].goal), (unsigned)TROPHY_COUNT);
    for (unsigned i = 0; i < TROPHY_COUNT; ++i) {
        int earned = progress[i].goal && progress[i].goal == progress[i].current;
        int hide = trophies[i].hidden && !earned;
        TROPHY_APPEND("<article class=%s><small class=%s>%s</small>%s<div><strong>%s</strong><em>%s</em></div>%s<span>",
            earned ? "earned" : "locked", trophies[i].tier, trophies[i].tier,
            hide ? "<details><summary>Hidden trophy</summary>" : "",
            trophies[i].name, trophies[i].hint, hide ? "</details>" : "");
        if (earned) TROPHY_APPEND("Earned");
        else if (progress[i].goal == 1) TROPHY_APPEND("Locked");
        else TROPHY_APPEND("%u / %u", progress[i].current, progress[i].goal);
        TROPHY_APPEND("</span></article>");
    }
    TROPHY_APPEND("</html>");
#undef TROPHY_APPEND
    return (int)used;
}

// cvAchievements vtable +0x50 awards, +0x70 tests ownership. IDs are
// zero-based and shared by the puzzle engine and the script VM's COMM 0x24.
// Guest callbacks never acquire the save lock or perform I/O.
#define TROPHY_ALL ((UINT64_C(1) << TROPHY_COUNT) - 1)
static volatile LONG64 trophy_bits, trophy_notices;
static uint64_t trophy_saved;
static int trophy_loaded;

static uint64_t trophy_add(volatile LONG64 *target, uint64_t mask) {
    LONG64 old = InterlockedCompareExchange64(target, 0, 0);
    for (;;) {
        LONG64 next = old | mask;
        if (next == old) return 0;
        LONG64 seen = InterlockedCompareExchange64(target, next, old);
        if (seen == old) return next ^ old;
        old = seen;
    }
}

unsigned catherine_trophy_owned(unsigned id) {
    return id < TROPHY_COUNT && (InterlockedCompareExchange64(&trophy_bits, 0, 0) & (UINT64_C(1)<<id));
}

static void trophy_merge(uint64_t mask, int notify) {
    uint64_t added = trophy_add(&trophy_bits, mask & (TROPHY_ALL-1));
    if (!added) return;
    if ((InterlockedCompareExchange64(&trophy_bits,0,0) & (TROPHY_ALL-1)) == TROPHY_ALL-1)
        added |= trophy_add(&trophy_bits, 1);
    if (notify) trophy_add(&trophy_notices, added);
}

void catherine_trophy_award(unsigned id) {
    if (id && id < TROPHY_COUNT) trophy_merge(UINT64_C(1)<<id, 1);
}

// Single render consumer. Present Platinum after the last ordinary trophy.
int catherine_trophy_notice(const char **name, const char **tier) {
    static unsigned active;
    static uint64_t expires;
    uint64_t now = GetTickCount64();
    if (now >= expires) {
        for (;;) {
            LONG64 mask = InterlockedCompareExchange64(&trophy_notices,0,0);
            if (!mask) return 0;
            active = 0;
            for (unsigned i=1; i<TROPHY_COUNT; ++i)
                if (mask & (UINT64_C(1)<<i)) { active=i; break; }
            if (InterlockedCompareExchange64(&trophy_notices,mask ^ (UINT64_C(1)<<active),mask)==mask) break;
        }
        expires = now + 4500;
    }
    *name = trophies[active].name;
    *tier = trophies[active].tier;
    return 1;
}

#define TROPHY_FILE "catherine-achievements.dat"
// Only called under save_lock. A failed read must never replace a ledger.
static int trophy_load(void) {
    if (trophy_loaded) return 1;
    HANDLE file = CreateFileA(TROPHY_FILE, GENERIC_READ, FILE_SHARE_READ, NULL,
                              OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        if (GetLastError() != ERROR_FILE_NOT_FOUND) return 0;
    } else {
        uint64_t words[3];
        LARGE_INTEGER size;
        DWORD n = 0;
        int ok = GetFileSizeEx(file,&size) && size.QuadPart == sizeof words &&
                 ReadFile(file,words,sizeof words,&n,NULL) && n == sizeof words &&
                 words[0] == UINT64_C(0x3130564549484341) && words[1] == ~words[2] &&
                 !(words[1] & ~TROPHY_ALL);
        CloseHandle(file);
        if (!ok) return 0;
        trophy_saved = words[1];
        trophy_merge(trophy_saved,0);
    }
    trophy_loaded = 1;
    return 1;
}

static int trophy_write(const char *destination, const void *data, DWORD length) {
    char path[96];
#ifdef _WIN32
    unsigned long pid = GetCurrentProcessId();
#else
    unsigned long pid = (unsigned long)getpid();
#endif
    snprintf(path,sizeof path,"catherine-achievements-%lu-%u.tmp",pid,++progress_temp_id);
    HANDLE file = CreateFileA(path,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if (file == INVALID_HANDLE_VALUE) return 0;
    DWORD n = 0;
    int ok = WriteFile(file,data,length,&n,NULL) && n == length && FlushFileBuffers(file);
    if (!CloseHandle(file)) ok = 0;
#ifdef _WIN32
    if (ok) ok = MoveFileExA(path,destination,MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
#else
    if (ok) ok = rename(path,destination) == 0;
#endif
    if (!ok) DeleteFileA(path);
    return ok;
}

static void trophy_refresh(void) {
    static TrophyProgress published[TROPHY_COUNT];
    static uint64_t retry;
    if (dev_save_active || (retry && GetTickCount64() < retry)) return;
    if (!trophy_load()) {
        if (!retry) fputs("Cannot read achievement ledger. Preserving existing file.\n",stderr);
        retry = GetTickCount64() + 30000;
        return;
    }
    TrophyProgress current[TROPHY_COUNT];
    int ready = progress_owner && !progress_scan_pending && !progress_dirty;
    if (ready) {
        trophy_evaluate(current,progress_base);
        uint64_t recovered = 0;
        for (unsigned i=1; i<TROPHY_COUNT; ++i)
            if (current[i].goal && current[i].current == current[i].goal) recovered |= UINT64_C(1)<<i;
        trophy_merge(recovered, published[0].goal != 0);
    }
    uint64_t bits = InterlockedCompareExchange64(&trophy_bits,0,0);
    if (bits != trophy_saved) {
        uint64_t words[] = {UINT64_C(0x3130564549484341),bits,~bits};
        if (!trophy_write(TROPHY_FILE,words,sizeof words)) {
            if (!retry) fputs("Cannot save achievements. Will retry.\n",stderr);
            retry = GetTickCount64() + 5000;
            return;
        }
        trophy_saved = bits;
    }
    if (!ready) return;
    current[0].current = 0;
    for (unsigned i=1; i<TROPHY_COUNT; ++i) {
        if (!current[i].goal) current[i].goal=1;
        if (bits & (UINT64_C(1)<<i)) {
            current[i].current=current[i].goal;
            ++current[0].current;
        }
    }
    if (!memcmp(current,published,sizeof current)) return;
    char *html = malloc(32768);
    int length = html ? trophy_report(html,32768,current) : 0;
    int ok = length && trophy_write("catherine-achievements.html",html,(DWORD)length);
    free(html);
    if (ok) {
        memcpy(published,current,sizeof current);
        retry = 0;
    } else retry = GetTickCount64() + 30000;
}
