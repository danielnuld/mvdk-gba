#include "player.h"

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

struct Unk0812E128 {
    u8 x00;
    u8 x01;
    u8 pad02[0x22];
};

#define LIST(o) ((struct ActionList *)(o)->x84)

extern u8 gUnk_03000387;
extern u8 gUnk_03001A30[];
extern struct Player *gUnk_030019AC;
extern s32 gUnk_03001B88;
extern s32 gUnk_03001BA4;
extern struct Player *gUnk_03001BD0;
extern u8 gUnk_0300038B;
extern u8 gUnk_0300038C;
extern u8 gUnk_03001B8C;
extern u8 gUnk_03001B84;
extern u8 gUnk_03001B80;
extern u8 gUnk_03001BA0;
extern u8 gUnk_03000389;
extern u8 gUnk_0300038A;
extern const struct Unk0812E128 gUnk_0812E128[];
extern u32 gUnk_030019A0;
extern u32 gUnk_03001A1C;

void sub_080410B4(s32 slot, s32 sound, s32 c);

void sub_0804A8E8(void)
{
    switch (gUnk_03000387) {
    case 0:
        if (gUnk_03001A30[3] + gUnk_03001A30[4] + gUnk_03001A30[5] > 2
            && (LIST(gUnk_030019AC)->x0C & 0x4000) && gUnk_03001B88 == gUnk_030019AC->y >> 8) {
            if ((gUnk_03001BA4 - (gUnk_030019AC->x >> 8) >= 0 ? gUnk_03001BA4 - (gUnk_030019AC->x >> 8)
                                                              : (gUnk_030019AC->x >> 8) - gUnk_03001BA4) <= 0x27) {
                gUnk_03000387 = 1;
                sub_080410B4(gUnk_03001BD0->x3D, 0x47, 0);
            }
        }
        break;
    case 1:
        if (gUnk_0300038B != 0 && ++gUnk_0300038C > 0x1C)
            gUnk_0300038B = 0;
        break;
    case 2:
        if (gUnk_03001B8C == 0 && gUnk_03001B84 == 0) {
            gUnk_03001B80++;
            if (gUnk_03001BA0 != 0 && gUnk_03001B80 == 0x1E) {
                gUnk_03001B8C = 1;
                gUnk_03000389 = 0;
                gUnk_0300038A = gUnk_0812E128[0].x01;
            }
        } else if (--gUnk_0300038A == 0) {
            if (++gUnk_03000389 > 1)
                gUnk_03000389 = 0;
            gUnk_0300038A = gUnk_0812E128[gUnk_03000389].x01;
        }
        if (gUnk_03001BD0->x04 == 5 && (LIST(gUnk_030019AC)->x0C & 0x4000)) {
            gUnk_030019A0 |= 0x20000000;
            if (gUnk_030019AC->x54 > 0x3C) {
                gUnk_03001A1C |= 0x4300;
                gUnk_03000387 = 3;
                gUnk_0300038B = 0;
                gUnk_03001B8C = 0;
            }
        }
        break;
    }
}
