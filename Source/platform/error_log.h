#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#ifdef __cplusplus
extern "C" {
#endif
// Init/context updates never create or write a log. Only report/fatal/crash do.
void catherine_error_init(void);
void catherine_error_gpu(const char *description);
void catherine_error_guest_provider(void (*provider)(char *, size_t));
void catherine_error_report(const char *category, const char *routine, const char *format, ...);
void catherine_error_fatal(const char *category, const char *routine, const char *format, ...);
void catherine_error_reportv(const char *category, const char *routine, const char *format, va_list args);
#ifdef _WIN32
void catherine_error_directory(const wchar_t *directory);
long catherine_error_exception(void *exception_pointers);
#endif
#ifdef __cplusplus
}
#endif
#define CATHERINE_ERROR(category, ...) catherine_error_report(category, __func__, __VA_ARGS__)
#define CATHERINE_FATAL(category, ...) catherine_error_fatal(category, __func__, __VA_ARGS__)
