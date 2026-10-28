#include "player.h"

extern struct Player *gUnk_0300195C;
extern const u8 gUnk_080B5424[2];
extern s32 gUnk_03001B94;
extern u8 gUnk_03001A50;

void sub_0804AAB8(void)
{
    u8 row = gUnk_0300195C->y >> 11;
    s32 t;
    s8 i;
    u8 u, v;
    const u8 *p;

    if (gUnk_0300195C->x32 > 0) {
        i = 0; do { do { do { do { asm("" :: "r"(i)); } while (0); } while (0); } while (0); } while (0);
        u = gUnk_080B5424[i];
        do { do { do { t = row << 24; } while (0); } while (0); } while (0);
        if (u > ({ s32 r = t >> 24; asm("" :: "X"(&&LA)); LA: p = gUnk_080B5424; r; })) {
            gUnk_03001B94 = u << 11;
            gUnk_03001A50 = 3;
            return;
        }
    l1:
        i++;
        if (i > 1)
            return;
        if ((v = *(const u8 *)((s32)i + (u32)p)) <= (t >> 24))
            goto l1;
    } else {
        i = 1; do { do { do { do { asm("" :: "r"(i)); } while (0); } while (0); } while (0); } while (0);
        u = gUnk_080B5424[i];
        do { do { do { t = row << 24; } while (0); } while (0); } while (0);
        if (u < ({ s32 r = t >> 24; asm("" :: "X"(&&LB)); LB: p = gUnk_080B5424; r; })) {
            gUnk_03001B94 = u << 11;
            gUnk_03001A50 = 3;
            return;
        }
    l2:
        i--;
        if (i < 0)
            return;
        if ((v = *(const u8 *)((s32)i + (u32)p)) >= (t >> 24))
            goto l2;
    }
    gUnk_03001B94 = v << 11;
    gUnk_03001A50 = 3;
}
