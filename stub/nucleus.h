#if !defined(NUCLEUS_H)
#define NUCLEUS_H

typedef unsigned long UNSIGNED;
typedef long SIGNED;
typedef unsigned char DATA_ELEMENT;
typedef int STATUS;
typedef unsigned long OPTION;

#define NU_SUSPEND 0xFFFFFFFFUL
#define NU_NO_SUSPEND 0

typedef struct NU_TASK_STRUCT {
    UNSIGNED words[42];
} NU_TASK;

#endif  // NUCLEUS_H
