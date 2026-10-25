#include "player.h"

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
    u8 pad_10[0x10];
    s16 *x20;
};

struct AnimFrame {
    u8 pad_00[3];
    s8 x03;
    u8 pad_04[0x20];
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern u8 gUnk_03001A24;
extern u8 gUnk_0300196C;
extern u8 gUnk_03000930;
extern u32 gUnk_030009C0;
extern struct Unk03000B90 gUnk_03000B90;
extern u32 gUnk_03001A1C;
extern u8 gUnk_030019DC;

void sub_0804AB60(void);
void sub_08040B28(void);
void sub_080035C0(u8, u8);
void sub_0804086C(struct Player *p);
void sub_08003458(s32 left, s32 top, s32 right, s32 bottom);
void sub_08003040(s32 left, s32 top, s32 right, s32 bottom);

void sub_08040C00(struct Player *p)
{
    if (p->x00 == 0) {
        s16 *h = ((struct ActionList *)p->x84)->x20;
        s32 top, left, bottom, right;

        if (h == NULL)
            h = (s16 *)p->x64;
        left = p->x + h[2];
        right = p->x + h[3];
        top = p->y + h[0];
        bottom = p->y + h[1];
        if (gUnk_03001A24) {
            gUnk_03001A24 = 0;
            gUnk_0300196C = 1;
            gUnk_03000930 = 0x40;
            if (gUnk_030009C0 == 5 || gUnk_030009C0 == 2) {
                if (!(gUnk_03000B90.x20 & 1))
                    gUnk_03001A1C |= 0x2000;
                else
                    sub_0804AB60();
            } else {
                sub_08040B28();
            }
            sub_080035C0(gUnk_0300196C, gUnk_030019DC);
        } else if (gUnk_03001A1C & 0x2000) {
            s32 dy = ((struct AnimFrame *)p->x88)[p->x02].x03 << 8;

            sub_0804086C(p);
            sub_08003458(left, top, right, bottom);
            if (((struct ActionList *)p->x84)->x0C & 0x4000)
                sub_08003040(left - 0x200, top, right + 0x200, bottom);
            else
                sub_08003040(left - 0x200, top + dy, right + 0x200, bottom + dy);
        }
    }
    p->x28 = p->x;
    p->x2C = p->y;
}
