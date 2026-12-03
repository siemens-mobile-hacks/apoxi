#pragma once
#include <stddef.h>

#if defined(__cplusplus)
extern "C" {
#endif

int memcmp(const void *a, const void *b, size_t size);
void *memcpy(void *dst, const void *src, size_t size);
int strcmp(const char *a, const char *b);
size_t strlen(const char *str);

#if defined(__cplusplus)
}
#endif
