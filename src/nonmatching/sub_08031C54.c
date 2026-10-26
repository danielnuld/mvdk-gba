/* NONMATCHING: registers only (a/b in r5/r4 swapped, table base hoisted) */
#include "global.h"

struct Entry {
    s32 a;
    s32 b;
};

extern u16 gUnk_03001708;
extern u16 gKeysPressed;

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

s32 sub_08031C54(s32 *a, s32 *b)
{
    if (b[0] == 0) {
        u16 k = gUnk_03001708;
        u16 up = k & 0x40;
        u16 down;
        if (up) {
            if (*a > 0) {
                (*a)--;
                sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            down = k & 0x80;
            if (down) {
                if (*a < b[2] - 1) {
                    (*a)++;
                    sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            } else if (gKeysPressed & 9) {
                struct Entry *t = (struct Entry *)(b + 3);
                sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                return t[*a].a;
            }
        }
    } else {
        if (gKeysPressed & 9) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            return b[3];
        }
        if (gKeysPressed & 2) {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            return b[5];
        }
    }
    return -1;
}
