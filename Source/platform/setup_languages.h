#pragma once
// Bit positions exchanged with LanguageBundle.cs. Keep the display order stable.
#ifdef _WIN32
#define SETUP_TEXT(s) L##s
typedef wchar_t SetupChar;
#else
#define SETUP_TEXT(s) s
typedef char SetupChar;
#endif
static const struct { const SetupChar *code, *label; } setup_languages[] = {
    {SETUP_TEXT("pt-BR"), SETUP_TEXT("Portuguese (Brazil)")},
    {SETUP_TEXT("pt-PT"), SETUP_TEXT("Portuguese (Portugal)")},
    {SETUP_TEXT("hi"), SETUP_TEXT("Hindi")},
    {SETUP_TEXT("ar"), SETUP_TEXT("Arabic (Modern Standard)")},
    {SETUP_TEXT("tr"), SETUP_TEXT("Turkish")},
    {SETUP_TEXT("bn"), SETUP_TEXT("Bengali")},
    {SETUP_TEXT("pa-Guru"), SETUP_TEXT("Punjabi (Gurmukhi)")},
    {SETUP_TEXT("es-MX"), SETUP_TEXT("Spanish (Mexico)")},
    {SETUP_TEXT("ur"), SETUP_TEXT("Urdu")},
    {SETUP_TEXT("ru"), SETUP_TEXT("Russian")},
};
enum { setup_language_count = sizeof(setup_languages)/sizeof(setup_languages[0]) };
#undef SETUP_TEXT
