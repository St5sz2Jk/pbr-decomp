#ifndef RUNTIME_MEM_H
#define RUNTIME_MEM_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// These are in .init because __start needs them before the other sections are set up.
__declspec(section ".init") void* memcpy(void* dst, const void* src, size_t count);
__declspec(section ".init") void __fill_mem(void* dst, int value, unsigned long length);
__declspec(section ".init") void* memset(void* dst, int ch, size_t count);

__declspec(weak) size_t strlen(const char* str);

#ifdef __cplusplus
}
#endif

#endif  // RUNTIME_MEM_H
