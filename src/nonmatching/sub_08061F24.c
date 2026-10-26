/* NONMATCHING: only registers differ (a's box in r5/sl/ip/r8 vs ROM ip/sl/r5/r8); declaration orders tried */
#include "player.h"

struct Cmd {
    u8 x00;
    u8 pad01;
    u16 x02;
    u8 pad04[0x18];
    u32 x1C;
    u8 pad20[0x8];
};

struct Unk84 {
    u8 pad_00[0xC];
    u32 x0C;
};

extern u8 gUnk_03001B54;
extern u16 gUnk_030006AC;
extern struct Player *gUnk_030019AC;
extern u8 gUnk_03001978;
extern u8 gUnk_030019A8;
extern u32 gUnk_03001A1C;

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct Cmd *, u16);
void sub_080410B4(u8 a, u32 b, u32 c);
void sub_0804138C(u32 a, u32 b, u16 c, u16 d);

void sub_08061F24(void)
{
    struct Cmd c0;
    struct Cmd c1;

    if (gUnk_03001B54 != 0 && gUnk_030006AC == 0) {
        struct Player *a = gUnk_030019AC;

        if (a->x5C & 0x2000000) {
            struct Player *b = &gPlayer[a->x48];
            s32 l = a->boxLeft;
            s32 r = a->boxRight;
            s32 t = a->boxTop;
            s32 bo = a->boxBottom;
            s16 *hb = (s16 *)b->hitbox;
            s32 bl = b->x + hb[2];
            s32 br = b->x + hb[3];
            s32 bt = b->y + hb[0];
            s32 bb = b->y + hb[1];

            if (r > bl && l < br && t < bb && bo > bt) {
                if (a->x40 == 0) {
                    struct Cmd *s = &c0;
                    memset(s, 0, sizeof(*s));
                    s->x00 = 0x25;
                    s->x02 = 0x1B;
                    s->x1C = 0x800;
                    sub_0803ED98(gUnk_030019AC, s, 0x1B);
                } else {
                    struct Cmd *s = &c1;
                    memset(s, 0, sizeof(*s));
                    s->x00 = 0x25;
                    s->x02 = 0x1F;
                    s->x1C = 0x800;
                    sub_0803ED98(gUnk_030019AC, s, 0x1F);
                }
            }
            sub_080410B4(gUnk_030019AC->x3D, 0x28, 0);
            gUnk_03001978 = 0;
            sub_0804138C(0xA, 0, gUnk_030019AC->x << 8 >> 16, gUnk_030019AC->y << 8 >> 16);
        } else {
            sub_080410B4(a->x3D, 0x49, 0);
            gUnk_03001A1C |= 0x10000000;
            gUnk_030019AC->x34--;
            if ((s8)gUnk_030019AC->x34 <= 0) {
                if (((struct Unk84 *)gUnk_030019AC->x84)->x0C & 0x4000)
                    gUnk_030019A8 = 1;
                else
                    gUnk_03001978 = 3;
            } else {
                gUnk_03001978 = 2;
            }
        }
        gUnk_030006AC = 0xB4;
    }
    gUnk_03001B54 = 0;
}
