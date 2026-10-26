#include "player.h"

struct ActList {
    u8 pad_00[0xC];
    u32 xC;
};

extern s16 gUnk_030012E4;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001978;
extern u8 gUnk_030019A8;
extern u8 gUnk_03000540;
extern u8 gUnk_08662A00[];
extern struct Player *gUnk_030019AC;

void sub_08039B64(u8 slot);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);

void sub_0805D428(struct Player *o)
{
    u8 id = o->x3D;
    s32 f;

    if (o->x54 > 0xC7 || (o->y >> 8) >= gUnk_030012E4) {
        sub_08039B64(id);
        return;
    }
    if (o->y > 0x5800)
        o->x5C &= 0xFFEFFFFF;
    if (o->x4C == 0) {
        if (gUnk_030019AC->x5C & 0x2000000) {
            gUnk_03001978 = 1;
            sub_08039B64(o->x3D);
        } else {
            u16 t = gUnk_030019AC->x04;
            if (!((((u16)(t - 0xF4) > 0x2B && (s16)t != 0x19 && (s16)t != 0x1A
                     && (u16)(t - 0x19A) > 3)
                    || gUnk_030019AC->boxTop < o->boxTop)
                   && (u16)(gUnk_030019AC->x04 - 0x1B) > 7)) {
                s32 x = o->x;
                if (x <= 0xFFF)
                    f = 1;
                else if (x <= 0x3FFF)
                    f = 0;
                else if (x <= 0x6FFF)
                    f = 1;
                else if (x > 0x9FFF) {
                    if (x > 0xD000)
                        f = 0;
                    else
                        f = 1;
                } else
                    f = 0;
                sub_080410B4(gUnk_030019AC->x3D, 0x75, 0);
                sub_0804A644(o, 7, f, gUnk_03000540, gUnk_08662A00);
            } else {
                sub_080410B4(gUnk_030019AC->x3D, 0x10, 0);
                gUnk_03001A1C |= 0x10000000;
                gUnk_030019AC->x34--;
                if ((s8)gUnk_030019AC->x34 <= 0) {
                    if (((struct ActList *)gUnk_030019AC->x84)->xC & 0x4000)
                        gUnk_030019A8 = 1;
                    else
                        gUnk_03001978 = 3;
                } else {
                    gUnk_03001978 = 2;
                }
                sub_08039B64(o->x3D);
            }
            return;
        }
    } else if (gUnk_030019AC->x5C & 0x2000000) {
        o->x4C = -1;
    }
    if ((o->x5C & 0xF0) >> 4 & 4) {
        sub_080410B4(o->x3D, 0xB8, 0);
        sub_08038DF4(0xFF, 0xB0, 0, (o->x >> 8) + 8, (o->y >> 8) + 8, 0);
        sub_08039B64(o->x3D);
    }
}
