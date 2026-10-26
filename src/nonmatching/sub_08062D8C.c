/* NONMATCHING: 2 instructions in the new-object block of the 0xC0 arm. After `id = sub_08038DF4(...)` the ROM
 * multiplies into a copy of id (adds r2, r0, #0; muls r2, r1, r2; adds r2, r2, r3 with gPlayer in r3); a block-scoped
 * id (u8/u16/s32, gPlayer[id] or a pointer) gives muls r1, r0, r1 (product in the 0xb0 register). Reusing the
 * function-scope idx gives the ROM's shape but idx in r3 and the D48 temps in r1/r0. Fixed already: literal -1
 * (no m variable: the ROM keeps -1 from the compare in r4 and rematerialises it after the 0xC1 arm), each goto F58
 * replaced by the first goto + the label inside the py test's if, s32 v for x34, 06DC -= 0x1E then 1D4C = 06DC,
 * chained 06BE = 06BC = 0. */
#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_030006B9;
extern u8 gUnk_08663C88[];
extern u8 gUnk_08663C74[];
extern u8 gUnk_08663C78[];
extern u8 gUnk_08663C7C[];
extern u32 gUnk_03001968;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern u8 gUnk_03001D48;
extern u16 gUnk_030006DC;
extern u16 gUnk_03001D4C;
extern s32 gUnk_03000B6C;
extern u16 gUnk_030006B0;
extern u8 *gUnk_030006B4;
extern u16 gUnk_030006BC;
extern u16 gUnk_030006BE;

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_08063134(u16);
void sub_08039B64(u8 slot);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);
void sub_0804106C(void);
void sub_08031A64(u32 a, s32 x, s32 y);
void sub_0804138C(u32 type, u32 dir, u32 x, u32 y);

u8 sub_08062D8C(struct Player *o)
{
    struct Player *p;
    struct Player *q;
    s32 idx;
    u32 k;

    k = ((u32 *)gUnk_030019AC->x84)[3] & 0x1000000;
    if (k) {
        sub_0804A644(o, 9, 0, gUnk_030006B9, gUnk_08663C88);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03001968 = o->x00;
        if (!(gUnk_03001A1C & 0x40000))
            gUnk_03001A1C |= 0x10000;
        return 1;
    }
    if ((gUnk_03001A1C & 0x10000000) && o->x04 != 0xB && o->x04 != 0xC) {
        sub_0804A644(o, 0xB, 0, gUnk_030006B9, gUnk_08663C88);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        return 0;
    }
    idx = o->x4C;
    if (idx > -1) {
        p = &gPlayer[idx];
        if (p->x00 == 0) {
            sub_080410B4(p->x3D, 0x49, 0);
            if ((p->x >> 8) + (((u8 *)p->x84)[1] >> 1) - ((o->x >> 8) + (((u8 *)o->x84)[1] >> 1)) < 0) {
                sub_0804A644(o, 6, 1, gUnk_030006B9, gUnk_08663C88);
                sub_08063134(0);
            } else {
                sub_0804A644(o, 6, 0, gUnk_030006B9, gUnk_08663C88);
                sub_08063134(1);
            }
        } else if (p->x00 == 0xC0) {
            if (gUnk_030019AC->x48 == idx) {
                sub_080410B4(gUnk_030019AC->x3D, 0x49, 0);
                if ((p->x >> 8) + (((u8 *)p->x84)[1] >> 1) - ((o->x >> 8) + (((u8 *)o->x84)[1] >> 1)) < 0) {
                    sub_0804A644(o, 6, 1, gUnk_030006B9, gUnk_08663C88);
                    sub_08063134(0);
                } else {
                    sub_0804A644(o, 6, 0, gUnk_030006B9, gUnk_08663C88);
                    sub_08063134(1);
                }
            } else {
                s32 px, py;
                if (!(((u32 *)p->x84)[3] & 0x800000))
                    goto F58;
                {
                s32 t = o->x04;
                py = p->y;
                if (t == 0xC && py < o->y + 0x10) {
F58:
                    o->x4C = -1;
                    o->x5C &= 0xFFFFFF00;
                    return 0;
                }
                }
                px = p->x;
                sub_08039B64(p->x3D);
                {
                    u8 id = sub_08038DF4(0xFF, 0xC1, 0, 0, 0, 0);

                    gUnk_03001D48--;
                    gPlayer[id].x = px - 0x800;
                    gPlayer[id].y = py - 0x800;
                }
                sub_0804106C();
            }
        } else if (p->x00 == 0xC1) {
            s8 h;
            s32 v = o->x34 - 1;
            o->x34 = v;
            gUnk_030006DC -= 0x1E;
            gUnk_03001D4C = gUnk_030006DC;
            h = v;
            if (h <= 0) {
                sub_0804A644(o, 0xF, 0, gUnk_030006B9, gUnk_08663C88);
                gUnk_030019A0 |= 0x20040000;
                gUnk_03000B6C += 0x1388;
                sub_08031A64(0x1388, (o->x >> 8) + 0x10, o->y >> 8);
            } else {
                if (h == 3) {
                    gUnk_030006B0 = 1;
                    gUnk_030006B4 = gUnk_08663C74;
                    gUnk_030006BE = gUnk_030006BC = 0;
                } else if (h == 2) {
                    gUnk_030006B0 = 1;
                    gUnk_030006B4 = gUnk_08663C78;
                    gUnk_030006BE = gUnk_030006BC = 0;
                } else if (h == 1) {
                    gUnk_030006B0 = 1;
                    gUnk_030006B4 = gUnk_08663C7C;
                    gUnk_030006BE = gUnk_030006BC = 0;
                }
                sub_0804A644(o, 0xD, o->x40, gUnk_030006B9, gUnk_08663C88);
            }
            sub_08071990(0x4A, 8, 0x10, 0x40, 0, 0x80, 0);
            o->x += 0x1000;
            o->y += -0x2000;
            gUnk_03001A1C |= 0x20000000;
            sub_0804138C(10, 0, (u16)((p->x >> 8) - 8), (u16)((p->y >> 8) + 0x10));
        } else {
            o->x4C = -1;
            o->x5C &= 0xFFFFFF00;
            return 0;
        }
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
        return 1;
    }
    return 0;
}