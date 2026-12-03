#pragma once

#if defined(__cplusplus)
extern "C" {
#endif

typedef int jmp_buf[11];

int setjmp(jmp_buf env);
void longjmp(jmp_buf env, int value);

#if defined(__cplusplus)
}
#endif
