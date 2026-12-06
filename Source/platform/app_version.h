#pragma once
#include <string>

extern "C" const char* catherine_app_version(void);
namespace catherine::app_version {
inline const char* label() {
    static const std::string value=std::string("[v")+catherine_app_version()+"]";
    return value.c_str();
}
inline const wchar_t* wide_label() {
    static const std::wstring value=[] {
        const std::string text=label();return std::wstring(text.begin(),text.end());
    }();
    return value.c_str();
}
}
