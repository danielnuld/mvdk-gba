#include "global.h"

struct E {
    u8 x0;
    u8 x1;
    u8 pad[0x22];
};

void sub_0801B288(s8 *a, s8 *b, s16 n, struct E *tbl)
{
    if (--*b <= 0) {
        (*a)++;
        if (*a >= n)
            *a = 0;
        *b = tbl[*a].x1;
    }
}
