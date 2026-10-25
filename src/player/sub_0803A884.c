#include "player.h"

struct Unk84 {
    u8 pad_00[0x8];
    u32 x08;
    u8 pad_0C[0x8];
    u16 x14;
};

extern u32 gUnk_03001A1C;
extern s8 gUnk_03000B80;
extern s16 gUnk_0300032C;
extern s16 gUnk_0300032E;
extern u32 gUnk_03000314;
extern u32 gUnk_03000318;
extern u32 gUnk_0300031C;
extern u32 gUnk_03000320;

void sub_0803D96C(struct Player *);
void sub_0803D800(struct Player *);
void sub_0803A510(struct Player *);
void sub_08041170(struct Player *);
void sub_0803D910(struct Player *);

void sub_0803A884(struct Player *p)
{
    u32 id = p->x00;

    if (id == 0) {
        if ((p->x0C & 8) || (gUnk_03001A1C & 0x1100)) {
            if (gUnk_03000B80 == 1 && (gUnk_03001A1C & 0x100)) {
                if (((struct Unk84 *)p->x84)->x08 & 0x1000000)
                    sub_0803D96C(p);
                else
                    sub_0803D800(p);
            } else if (((struct Unk84 *)p->x84)->x14 != 0) {
                p->x32 = id;
                p->x30 = id;
            }
        } else if (((struct Unk84 *)p->x84)->x14 != 0) {
            if (((struct Unk84 *)p->x84)->x08 & 0x1000000)
                sub_0803D96C(p);
            else
                sub_0803D800(p);
        } else {
            p->x50 = 0;
        }
    } else if (id == 0x80) {
        if (((struct Unk84 *)p->x84)->x08 & 0x10000) {
            if (!(gUnk_03001A1C & 0x1100)) {
                if (gUnk_0300032C != 0) {
                    p->x30 = gUnk_0300032C;
                    gUnk_0300032C = 0;
                }
                if (gUnk_0300032E != 0) {
                    p->x32 = gUnk_0300032E;
                    gUnk_0300032E = 0;
                }
                sub_0803A510(p);
            } else {
                if (p->x30 != 0) {
                    gUnk_0300032C = p->x30;
                    p->x30 = 0;
                }
                if (p->x32 != 0) {
                    gUnk_0300032E = p->x32;
                    p->x32 = 0;
                }
            }
        } else {
            *(u16 *)((u8 *)p + 0x90) = 0;
            *(u16 *)((u8 *)p + 0x92) = 0;
            gUnk_03000314 = 0;
            gUnk_03000318 = 0;
            p->x30 = 0;
            p->x32 = 0;
            gUnk_0300031C = 0;
            gUnk_03000320 = 0;
        }
    } else if (id == 0xAA) {
        if ((p->x0C & 8) || (gUnk_03001A1C & 0x101908)) {
            p->x32 = 0;
            p->x30 = 0;
        } else if (((struct Unk84 *)p->x84)->x14 != 0) {
            if (((struct Unk84 *)p->x84)->x08 & 0x1000000)
                sub_08041170(p);
            else
                sub_0803D910(p);
        } else {
            p->x50 += p->x32;
        }
    } else {
        if ((p->x0C & 8) || (gUnk_03001A1C & 0x101900)) {
            p->x32 = 0;
            p->x30 = 0;
        } else if (((struct Unk84 *)p->x84)->x14 != 0) {
            if (((struct Unk84 *)p->x84)->x08 & 0x1000000)
                sub_08041170(p);
            else
                sub_0803D910(p);
        } else {
            p->x50 += p->x32;
        }
    }
}
