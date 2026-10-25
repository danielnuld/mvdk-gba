#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];
extern u32 gUnk_03001A1C;
extern u8 gUnk_03000455;
extern u8 gUnk_03000450;
extern u32 gUnk_030019A0;
extern s32 gUnk_03000B6C;
extern u8 gUnk_03000434;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08071E14(u32);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0805A698(s32);
void sub_08031A64(s32, s32, s32);

u8 sub_0805A304(struct Player *o)
{
    struct Player *p;

    if (((u32 *)gUnk_030019AC->x84)[3] & 0x1000000) {
        sub_0804A644(o, 0x12, 0, gUnk_0300042F, gUnk_08660EA8);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        if (!(gUnk_03001A1C & 0x40000))
            gUnk_03001A1C |= 0x10000;
        return 1;
    }
    if (o->x4C >= 0) {
        p = &gPlayer[o->x4C];
        if (p->x00 == 0) {
            if ((s8)p->x34 > 0 && (u16)(p->x04 - 0x19) > 0x35 && (s8)o->x34 > 0) {
                sub_080410B4(p->x3D, 0x10, 0);
                gUnk_03001A1C |= 0x10000000;
                if ((p->x >> 8) + (((u8 *)p->x84)[1] >> 1) - ((o->x >> 8) + (((u8 *)o->x84)[1] >> 1)) < 0) {
                    sub_0804A644(o, 9, 1, gUnk_0300042F, gUnk_08660EA8);
                    sub_0805A698(0);
                } else {
                    sub_0804A644(o, 9, 0, gUnk_0300042F, gUnk_08660EA8);
                    sub_0805A698(1);
                }
                o->x4C = -1;
                o->x5C &= 0xFFFFFF00;
                return 1;
            }
        } else if ((u16)(p->x00 - 0x9E) < 2
                   && ((((u32 *)p->x84)[3] & 0x800000) != 0 || p->x54 == 0)) {
            if (gUnk_03000455 > 2)
                gUnk_03000455--;
            gUnk_03000450++;
            o->x34--;
            gUnk_03001A1C |= 0x20000000;
            sub_080410B4(o->x3D, 0x4A, 0);
            if ((s8)o->x34 > 0) {
                sub_0804A644(o, 0xA, o->x40, gUnk_0300042F, gUnk_08660EA8);
            } else {
                sub_0804A644(o, 0xC, o->x40 ^ 1, gUnk_0300042F, gUnk_08660EA8);
                o->x += 0x1000;
                o->y += -0x2000;
                sub_08071E14(0x12);
                sub_08071E14(0x3D);
                sub_08071E14(0x3E);
                gUnk_030019A0 |= 0x20040000;
                gUnk_03000B6C += 0x1388;
                sub_08031A64(0x1388, (o->x >> 8) + 0x10, o->y >> 8);
                gUnk_03000434 = 1;
            }
            o->x4C = -1;
            o->x5C &= 0xFFFFFF00;
            return 1;
        }
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
    return 0;
}
