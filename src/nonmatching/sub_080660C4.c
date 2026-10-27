/* NONMATCHING: the three 'ldr r1,[r5,#0x20]; asrs r0,r1,#8' loads come out as 'ldr r0; asrs r0,r0'; registers
 * only (local-alloc gives the load pseudo r0 here). Tried: no xs, xs = o->x then (xs >> 8), u32/s16/u8 xs, two
 * variables, block-scoped xs/x, a switch, o->x00 in a u16/u32 local, an inline returning o->x >> 8, / 256, one variable for o->x00 and the shifted x, compare forms ((xs = ..) ==, (x = o->x) >> 8, u32 casts).
 * Round 7: do-while around the shift / load, xs = o->x with (xs >> 8) at function scope, an s32 inline compare: still tied to r0.
 * Round 8 (-dg): with a function-scope load var (xs = o->x; (xs >> 8) == K) the load is global but dies in the asrs,
 * so it does not conflict with the result and still gets r0; the ROM's r1 needs the load live past the shift. Also
 * tried: xs >>= 8, do-while on load/shift, *(s32 *)((u8 *)o + 0x20), a pointer local to o->x, u16 t = o->x00 (22). */
#include "player.h"

struct Mario {
    u8 pad_00[0x40];
    u8 x40;
    u8 x41;
    u8 x42;
    u8 pad_43[0x11];
    u32 x54;
    u32 x58;
    u32 x5C;
};

extern struct Mario *gUnk_030006E0;
extern const u8 gUnk_086648A8[];
extern const u8 gUnk_08664A68[];
extern const u8 gUnk_08664C28[];

void sub_0804A748(void *box, struct Player *o, u32 anim, u8 dir, u8 x3f, const u8 *tab);
void sub_08071D9C(u32 a);
void sub_08040FC0(u32 a);
u32 sub_080410B4(s32 slot, u32 id, u32 vol);

void sub_080660C4(struct Player *o)
{
    s32 xs;

    if (o->x00 == 0x1A) {
        xs = o->x >> 8;
        if (xs == 0x70) {
            sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 6, o->x40, gUnk_030006E0->x40, gUnk_086648A8);
            sub_08071D9C(gUnk_030006E0->x54);
            sub_080410B4(o->x3D, 0xBC, 0);
        } else {
            sub_08040FC0(gUnk_030006E0->x54);
        }
    } else if (o->x00 == 0x1B) {
        xs = o->x >> 8;
        if (xs == 0x80) {
            sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 6, o->x40, gUnk_030006E0->x41, gUnk_08664A68);
            sub_08071D9C(gUnk_030006E0->x58);
        } else {
            sub_08040FC0(gUnk_030006E0->x58);
        }
    } else if (o->x00 == 0x1C) {
        xs = o->x >> 8;
        if (xs == 0x90) {
            sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 6, o->x40, gUnk_030006E0->x42, gUnk_08664C28);
            sub_08071D9C(gUnk_030006E0->x5C);
        } else {
            sub_08040FC0(gUnk_030006E0->x5C);
        }
    }
}
