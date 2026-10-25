#include "player.h"

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

struct AnimFrame {
    u8 pad_00[3];
    s8 x03;
    u8 pad_04[0x20];
};

extern u32 gUnk_03001A1C;
extern s8 gUnk_03001A20;
extern s32 gUnk_03001988;
extern s8 gUnk_030019D8;
extern u8 gUnk_03001A60;
extern u8 gUnk_03000BDC;
extern s32 gUnk_03001BA4;
extern s32 gUnk_03001B88;
extern u8 gUnk_03001A28;

void sub_08034238(void);
void sub_08033588(s32 x, s32 y, s32 n);
s32 sub_08033658(void);
void sub_08034384(s32 x, s32 n);
void sub_0803446C(s32 y, s32 n);
void sub_0803432C(void);
void sub_0803430C(void);
void sub_08033704(void);
void sub_08033FAC(s16 x, s16 y);

void sub_0804086C(struct Player *p)
{
    u32 flags = gUnk_03001A1C;
    s8 state;
    s32 y;

    if (flags & 0x4300)
        return;
    state = gUnk_03001A20;
    if (state == 0) {
        y = p->y + ((((struct AnimFrame *)p->x88)[p->x02].x03 - gUnk_03001988) << 8);
        if (gUnk_030019D8 == 0) {
            sub_08034238();
            sub_08033588(p->x - 0x6400, (y & ~0xFF) + 0x3200, 0x200);
            gUnk_030019D8 = 1;
        } else if (gUnk_030019D8 == 1) {
            if (sub_08033658()) {
                flags = gUnk_03001A1C & ~0x800000;
                gUnk_030019D8 = 4;
                gUnk_03001A1C = (flags | 0x80000) & 0xFFEFEFFF;
                gUnk_03001A60 = 0;
                gUnk_03000BDC = 0;
            }
        } else if (gUnk_030019D8 == 2) {
            if (sub_08033658()) {
                gUnk_030019D8 = 4;
                gUnk_03001A1C = (gUnk_03001A1C | 0x80000) & 0xFFEFEFFF;
                gUnk_03001A60 = 0;
                gUnk_03000BDC = 0;
            }
        } else if (gUnk_030019D8 == 3) {
            if ((u16)(p->x04 - 0x280) <= 8) {
                gUnk_030019D8 = 4;
                gUnk_03001A1C = (flags | 0x80000) & 0xFFEFEFFF;
                gUnk_03001A60 = 0;
                gUnk_03000BDC = 0;
            } else if ((((struct ActionList *)p->x84)->x0C & 0x4000) && p->x43 == -1) {
                gUnk_030019D8 = 4;
                gUnk_03001A1C = (flags | 0x80000) & 0xFFEFEFFF;
                gUnk_03001A60 = 0;
                gUnk_03000BDC = 0;
            } else {
                sub_08034384(p->x - 0x6400, 0x14);
                sub_0803446C((y & ~0xFF) + 0x3200, 0x400);
                sub_08033658();
            }
        } else if ((u16)(p->x04 - 0x280) > 8) {
            if (p->x30 != 0 || p->x != p->x28) {
                sub_08034384(p->x - 0x6400, 10);
            } else {
                sub_0803432C();
                sub_0803430C();
            }
            sub_08033704();
            if (!(((struct ActionList *)p->x84)->x0C & 0x4000) || p->x43 > 0) {
                sub_0803446C((y & ~0xFF) + 0x3200, 0x400);
                gUnk_030019D8 = 3;
            }
        }
    } else if (state == 5) {
        sub_08033FAC(gUnk_03001BA4 * 2 - 0xF0, gUnk_03001B88 * 2 - 0xA0);
        if (--gUnk_03001A28 == 0) {
            s32 y2 = p->y + ((((struct AnimFrame *)p->x88)[p->x02].x03 - 0x50) << 8);
            sub_08034238();
            sub_08033588(p->x - 0x6400, y2, 0x300);
            gUnk_03001A20 = 0;
            gUnk_030019D8 = 1;
        }
    } else if (state == 6) {
        sub_08033658();
    } else if (state == 7) {
        gUnk_03001A1C = flags | 0x80000;
        sub_08033FAC(0, 0x10);
    }
}
