/* NONMATCHING: only register allocation differs at the sub_08038DF4 result (id): ROM keeps it in r0 and multiplies into it (muls r0, r1, r0 with 0xB0 in r1), ours moves it to r3 and multiplies into the 0xB0 register (14 differing lines). */
#include "player.h"

struct HitEntry {
    u8 x00;
    u8 x01;
    u16 x02;
    s16 x04;
    u8 pad06[0xA];
    u8 x10;
    u8 pad11;
    s16 x12;
    s16 x14;
    u8 pad16[6];
    u32 x1C;
    u32 x20;
};

struct E84CData {
    u8 pad00[8];
    u32 x08;
    u32 x0C;
    u8 pad10[4];
    u16 x14;
};

struct AnimFrame {
    struct E84CData *x00;
    u32 x04;
    struct OamData *oam;
    u32 x0C;
    u32 x10;
    u32 x14;
};

struct Anim {
    struct AnimFrame *frames;
    u16 x04;
    u8 palette;
    u8 x07;
    u16 x08;
    u16 count;
};

extern s8 gUnk_03001934;
extern u8 gUnk_03001B60;
extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001958;
extern u32 gUnk_03001A1C;
extern u16 *gUnk_03001A54;
extern u8 gUnk_03001A50;
extern u8 gUnk_03001B68;
extern u16 gUnk_03001D4C;
extern u8 gUnk_030019EC;
extern u8 gUnk_0300197C;
extern u32 gUnk_03001938;
extern u32 gUnk_03001968;
extern u8 gUnk_03001A60;

struct Anim *sub_08038D1C(u8 type);
void sub_0800EFD8(s32 x, s32 y, u32 a);
void sub_0800F000(void);
void sub_0804F920(u32 a);
void sub_0803E1F4(struct Player *obj, struct HitEntry *e);
void sub_08003B78(u8 a);
void sub_0803E69C(struct Player *obj, struct HitEntry *e);
u8 sub_08038DF4(u8 a, u8 b, s32 c, u16 x, u16 y, u32 f);
void sub_0803E32C(struct Player *obj, struct HitEntry *e);
void sub_08039B64(u8 index);
void sub_0803DD20(struct Player *obj, struct AnimFrame *frame, struct HitEntry *e);

void sub_0803E84C(struct Player *obj, struct HitEntry *e, u16 frameNum)
{
    struct Anim *anim = sub_08038D1C(obj->x00);
    struct AnimFrame *frame;
    s32 my, t, d;
    u8 id;

    if (anim->count <= (s16)frameNum)
        return;

    if (gUnk_03001934 == -1) {
        if (e->x20 & 0x10) {
            sub_0800EFD8((s32)obj->x10 >> 8, (s32)obj->x14 >> 8, 0x12);
            gUnk_03001934 = 1;
        }
    } else if (e->x20 & 0x20) {
        gUnk_03001B60 = 0;
        sub_0800F000();
        gUnk_03001934 = -1;
    }

    if (e->x20 & 0x400) {
        if (obj->x3D == (s8)gUnk_030019AC->x43) {
            gUnk_030019AC->x43 = 0xFF;
            gUnk_030019AC->x4C = -1;
        }
    } else if (e->x20 & 0x1000000) {
        my = gUnk_030019AC->y >> 8;
        t = (obj->y >> 8) - 0x20;
        d = my - t;
        if (d >= 0 ? d <= 2 : t - my <= 2)
            gUnk_030019AC->x43 = obj->x3D;
    }

    if (e->x20 & 0x4000000) {
        id = obj->x3D;
        if (id == gUnk_03001958) {
            gUnk_03001A1C &= ~7;
            gUnk_03001A54[id] = 0;
        }
    }

    if (e->x20 & 0x10000000)
        sub_0804F920(1);
    else if (e->x20 & 0x20000000)
        sub_0804F920(0);

    if (!(e->x1C & 0x800000))
        obj->x50 = 0;
    if ((s8)obj->x40 <= 1)
        obj->x0A = obj->x40;
    if (e->x1C & 0x40000000)
        gUnk_03001A1C |= 0x8000;
    if (e->x20 & 2)
        gUnk_03001A50 = 2;
    if ((e->x20 & 1) && gUnk_03001B68 != 0)
        gUnk_030019AC->x += e->x04 << 8;

    frame = &anim->frames[(s16)frameNum];
    obj->x04 = frameNum;
    if (e->x20 & 4) {
        obj->x10 = obj->x;
        obj->x14 = obj->y;
    }
    if (e->x1C & 8)
        sub_0803E1F4(obj, e);
    if (e->x20 & 0x2000000) {
        gUnk_03001D4C = 0;
        sub_08003B78(gUnk_030019EC);
        gUnk_030019EC ^= 1;
        gUnk_0300197C = 4;
    }

    obj->oam = *frame->oam;
    if (obj->x00 == 0xBC || obj->x00 == 0xC0) {
        if (e->x20 & 0x8000000)
            obj->x60 |= 0x4000;
        else
            obj->oam.paletteNum = anim->palette;
    } else {
        obj->oam.paletteNum = anim->palette;
    }
    obj->oam.x = obj->x >> 8;
    obj->oam.y = obj->y >> 8;
    obj->x88 = frame->x04;
    obj->x94 = frame->x0C;
    obj->x8C = (u32)frame->oam;
    obj->x84 = (u32)frame->x00;

    if (e->x1C & 0x2000) {
        gUnk_03001A1C |= 0x1000;
        gUnk_03001938 |= 0x2000;
        gUnk_03001968 = obj->x3D;
        gUnk_03001A60 = 0x32;
    } else if (e->x1C & 0x4000) {
        gUnk_03001A1C |= 0x4300;
    } else if (e->x20 & 0x4000) {
        gUnk_03001A1C |= 0x1000000;
    } else if (e->x1C & 0x8000) {
        gUnk_03001A1C |= 0x1800;
        gUnk_03001A60 = 0xFA;
    }

    if (e->x1C & 0x40) {
        if (e->x20 & 0x400000) {
            sub_0803E69C(obj, e);
        } else {
            if (e->x1C & 0x80)
                id = sub_08038DF4(0xFF, e->x10, -1, (obj->x + e->x12) >> 8, (obj->y + e->x14) >> 8, 0);
            else
                id = sub_08038DF4(0xFF, e->x10, -1, e->x12 >> 8, e->x14 >> 8, 0);
            obj->x48 = id;
            gPlayer[id].x48 = obj->x3D;
        }
    }

    if (e->x1C & 0x1000)
        sub_0803E32C(obj, e);

    if ((s32)e->x1C < 0) {
        obj->x5C &= ~0x2000000;
        if (obj->x00 == 0) {
            if (gUnk_03001A1C & 1)
                gUnk_03001A1C |= 4;
            if (gUnk_03001A1C & 0x10)
                gUnk_03001A1C &= ~0x10;
        }
        sub_08039B64(obj->x48);
        obj->x48 = -1;
    }

    if (frame->x00->x08 & 0x40000000) {
        obj->x5C |= 0x40000000;
        if (e->x20 & 0x200000)
            obj->x02 = obj->x03 - obj->x02;
    } else if (e->x1C & 0x200) {
        obj->x5C &= ~0x40000000;
    } else if (e->x20 & 0x200000) {
        obj->x5C &= ~0x40000000;
        obj->x02 = obj->x03 - obj->x02;
    } else if (obj->x5C & 0x40000000) {
        if (++obj->x02 >= obj->x03)
            obj->x02 = 0;
        obj->x5C &= ~0x40000000;
    } else {
        obj->x5C &= ~0x40000000;
        obj->x02 = 0;
    }

    if (e->x1C & 0x2000000) {
        if (!(((struct E84CData *)obj->x84)->x0C & 0x4000000))
            obj->x08++;
        if (obj->x08 >= ((struct E84CData *)obj->x84)->x14)
            obj->x08 = ((struct E84CData *)obj->x84)->x14 - 1;
    } else {
        obj->x08 = 0;
    }
    if (!(e->x1C & 0x200) && !(e->x20 & 0x200000))
        obj->x02 = 0;

    sub_0803DD20(obj, frame, e);
}
