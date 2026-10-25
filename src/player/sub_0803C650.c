#include "player.h"

struct HitEntry {
    u8 x00;
    u8 x01;
    u16 x02;
    u8 pad04[7];
    u8 x0B;
    u8 pad0C[0x10];
    u32 x1C;
    u32 x20;
    u8 (*func)(struct Player *obj, struct HitEntry *e);
};

struct HitFrame {
    u8 count;
    u8 pad01[0x23];
    struct HitEntry *entries;
};

extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern s32 gUnk_03000B6C;
extern u32 gUnk_03001958;
extern u16 *gUnk_03001A54;
extern u8 gUnk_03001E40[];

s8 sub_0803B738(struct Player *a, struct Player *obj);
void sub_0803C2A0(struct Player *obj);
void sub_0803C4C8(struct Player *obj);
void sub_080382EC(struct Player *a, u8 b, u32 flags, u8 d);
void sub_080424D8(u32 a);
void sub_080424F8(void);
void sub_08031A64(u32 amount, s32 x, s32 y);
void sub_0803ED98(struct Player *obj, struct HitEntry *e, s16 val);
void sub_0803E84C(struct Player *obj, struct HitEntry *e, s16 val);
void sub_08039B64(u8 index);
void sub_0803AEF8(struct Player *obj, s16 a, s16 b);

u32 sub_0803C650(struct Player *a, struct Player *obj)
{
    struct HitFrame *frame = (struct HitFrame *)obj->x84;
    s16 found = -1;
    u16 val;
    s16 i;
    struct HitEntry *e;
    u16 t;

    if (obj->x00 == 0) {
        found = sub_0803B738(a, obj);
        if (found >= 0)
            return 1;
        for (i = 0; i < ((struct HitFrame *)obj->x84)->count; i++) {
            if (frame->entries[i].func(obj, &frame->entries[i])) {
                found = i;
                val = frame->entries[i].x02;
                break;
            }
        }
    } else {
        if (obj->x00 == 0xBC) {
            if ((obj->x60 & 0x4000) && !(gUnk_03001A1C & 0x75F00))
                sub_0803C2A0(obj);
        } else if (obj->x00 == 0xC0) {
            if (!(gUnk_03001A1C & 0x75F00) && !(gUnk_030019A0 & 0x40000)) {
                if (obj->x60 & 0x4000)
                    sub_0803C4C8(obj);
                else
                    obj->x90++;
            }
        }
        if (!(gUnk_03001A1C & 0x900) || obj->x00 <= 99) {
            for (i = 0; i < ((struct HitFrame *)obj->x84)->count; i++) {
                if (frame->entries[i].func(obj, &frame->entries[i])) {
                    found = i;
                    val = frame->entries[i].x02;
                    break;
                }
            }
        }
    }

    if (found < 0)
        goto ret0;
    e = &frame->entries[found];
    t = obj->x04;
    if (e->x1C & 0x1000000) {
        obj->x0C |= 8;
        obj->x3A = val;
        obj->x3F = found;
        goto ret0;
    }
    sub_080382EC(a, e->x0B, e->x1C, e->x01);
    if (e->x20 & 0x100)
        gUnk_03001A1C &= ~0x200000;
    else if (e->x20 & 0x200)
        gUnk_03001A1C |= 0x200000;
    else if (e->x20 & 0x40)
        sub_080424D8(0x2D0);
    if (e->x20 & 0x80)
        sub_080424F8();
    if (e->x20 & 0x10000) {
        if (obj->x4C > 0) {
            struct Player *o = &gPlayer[obj->x4C];
            struct Player *p = o;
            u32 n;
            s32 px, py;
            if (o->xAC == 0)
                p = &gPlayer[obj->x3D];
            n = p->xAC;
            gUnk_03000B6C += n * o->x0D;
            px = p->x >> 8;
            py = p->y >> 8;
            sub_08031A64(o->x0D * n, px, py);
            o->x0D <<= 1;
        }
    } else if (e->x20 & 0x20000) {
        gUnk_03000B6C -= 100;
    }
    if (e->x1C & 0x10) {
        if (obj->x00 == 0)
            sub_0803ED98(obj, e, obj->x04);
        else
            sub_0803E84C(obj, e, obj->x04);
    } else {
        if (obj->x00 == 0)
            sub_0803ED98(obj, e, val);
        else
            sub_0803E84C(obj, e, val);
    }
    obj->x5C &= 0xFFFFF3FF;
    obj->x60 &= 0xBFF0FFFF;
    if (e->x1C & 0x10) {
        u8 id = obj->x3D;
        if (id == gUnk_03001958 && (gUnk_03001A1C & 1)) {
            gUnk_03001A1C &= ~7;
            gUnk_03001A54[id] = 0;
        }
        if (obj->x00 != 5) {
            if (obj->x00 == 0xBB)
                gUnk_03001E40[obj->x48]--;
            sub_08039B64(obj->x3D);
        }
    } else {
        a->x99 = 1;
        sub_0803AEF8(obj, t, val);
    }
    return 1;
ret0:
    return 0;
}
