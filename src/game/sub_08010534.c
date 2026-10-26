#include "global.h"

struct Slot {
    u8 x0, x1, x2;
    u8 flags;
    u8 x4, x5, x6, x7;
};

struct Big {
    u8 pad[0x10];
    struct Slot a[0x30];
    struct Slot c[0x30];
    struct Slot d[2];
    struct Slot e[6];
    struct Slot g[6];
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern struct Big *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000B80;
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_03001BA0;
extern u8 gUnk_03000C20;

void sub_0802F168(u8 a, u8 *b);

void sub_08010534(u8 a, u8 b, u8 *f)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + *gUnk_080788F4 * 0x37C);
    s32 mode;

    if (gUnk_03000BB4 != 0) {
        sub_0802F168(b, f);
        return;
    }
    mode = gUnk_03000B80;
    if (mode == 0) {
        if (gUnk_03000B90.x20 & 1) {
            if ((p->a[a * 8 + 6].flags & 7) <= 5) {
                p->a[a * 8 + 6].flags &= 0xF8;
                p->a[a * 8 + 6].flags |= gUnk_03001BA0;
            }
            p->a[a * 8 + 6].flags |= 0x80;
        } else if (gUnk_03000B90.x20 & 2) {
            if ((p->a[a * 8 + 7].flags & 7) <= 5) {
                p->a[a * 8 + 7].flags &= 0xF8;
                p->a[a * 8 + 7].flags |= gUnk_03000C20;
            }
            p->a[a * 8 + 7].flags |= 0x80;
        } else {
            b >>= 1;
            if (p->a[a * 8 + b].x0 == 0 || p->a[a * 8 + b].x1 == 0 || p->a[a * 8 + b].x2 == 0) {
                p->a[a * 8 + b].x0 = f[0] != 0;
                p->a[a * 8 + b].x1 = f[1] != 0;
                p->a[a * 8 + b].x2 = f[2] != 0;
            }
            p->a[a * 8 + b].flags |= 0x80;
        }
    } else if (mode == 1) {
        if (b == 6) {
            if ((p->c[a * 8 + 6].flags & 7) <= 5) {
                p->c[a * 8 + 6].flags &= 0xF8;
                p->c[a * 8 + 6].flags |= gUnk_03000C20;
            }
            p->c[a * 8 + 6].flags |= 0x80;
        } else if (p->c[a * 8 + b].x0 == 0 || p->c[a * 8 + b].x1 == 0 || p->c[a * 8 + b].x2 == 0) {
            p->c[a * 8 + b].x0 = f[0] != 0;
            p->c[a * 8 + b].x1 = f[1] != 0;
            p->c[a * 8 + b].x2 = f[2] != 0;
        }
        p->c[a * 8 + b].flags |= 0x80;
    } else if (mode == 4) {
        p->d[0].flags |= 0x80;
    } else if (mode == 5) {
        p->d[1].flags |= 0x80;
    } else if (mode == 2) {
        if (p->e[a].x0 == 0 || p->e[a].x1 == 0 || p->e[a].x2 == 0) {
            p->e[a].x0 = f[0] != 0;
            p->e[a].x1 = f[1] != 0;
            p->e[a].x2 = f[2] != 0;
        }
        p->e[a].flags |= 0x80;
    } else if (mode == 3) {
        if (p->g[a].x0 == 0 || p->g[a].x1 == 0 || p->g[a].x2 == 0) {
            p->g[a].x0 = f[0] != 0;
            p->g[a].x1 = f[1] != 0;
            p->g[a].x2 = f[2] != 0;
        }
        p->g[a].flags |= 0x80;
    }
}
