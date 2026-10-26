#include "global.h"

struct Entry {
    s32 a;
    s32 b;
};

struct Menu {
    s32 x00;
    s32 x04;
    s32 count;
    struct Entry e[1];
};

extern u16 gUnk_03001708;
extern u16 gKeysPressed;

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

s32 sub_08031C54(s32 *a, struct Menu *b)
{
    if (b->x00 == 0) {
        u16 up = gUnk_03001708 & 0x40;
        u16 down;
        if (up) {
            if (*a > 0) {
                (*a)--;
                sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            down = gUnk_03001708 & 0x80;
            if (down) {
                if (*a < b->count - 1) {
                    (*a)++;
                    sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            } else if (gKeysPressed & 9) {
                sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                return b->e[*a].a;
            }
        }
    } else {
        if (gKeysPressed & 9) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            return b->e[0].a;
        }
        if (gKeysPressed & 2) {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            return b->e[1].a;
        }
    }
    return -1;
}
