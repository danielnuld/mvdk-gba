#include "player.h"

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

#define LIST(o) ((struct ActionList *)(o)->x84)

struct Unk03000398 {
    s32 x00;
    s32 x04;
    u8 x08;
    u8 x09;
    u8 x0A;
    u8 x0B;
};

extern s16 gUnk_030003A8;
extern struct Player *gUnk_03001BD4;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A60;
extern s8 gUnk_030003B9;
extern struct Player *gUnk_030019AC;
extern struct Unk03000398 gUnk_03000398;

void sub_08053278(void);

void sub_0804FBAC(void)
{
    if (gUnk_030003A8 > -1) {
        gUnk_030003A8++;
        if (gUnk_030003A8 > 0x12B) {
            gPlayer[gUnk_03001BD4->x3D].x99 = 1;
            gUnk_030003A8 = -1;
            gUnk_03001A1C &= ~0x4000000;
        } else {
            u16 blink = gUnk_030003A8 & 4;

            if (gUnk_03001BD4->x04 > 0x37)
                gPlayer[gUnk_03001BD4->x3D].x99 = 1;
            else
                gPlayer[gUnk_03001BD4->x3D].x99 = blink;
        }
    }
    if (gUnk_03001A60 == 0) {
        if (gUnk_030003B9 != 0 && (LIST(gUnk_030019AC)->x0C & 0x4002))
            sub_08053278();
        if (--gUnk_03000398.x0B == 0) {
            gUnk_03000398.x09++;
            if (gUnk_03000398.x09 >= gUnk_03000398.x0A)
                gUnk_03000398.x09 = 0;
            gUnk_03000398.x0B = 0;
        }
    }
}
