/* NONMATCHING: one register. The ROM stores l.x0C = 0 from a fresh `movs rX, #0` (after the shared zero register r4
 * is set, or at the top of the function in sub_08053BB8), while this C reuses r4 for it. Tried: u8/u16/s16/s32 `id`
 * counters (`l.x0C = id++`, as sub_08053CD0 does with sl), bitfields, a cast-pointer store, s16 field.
 * The x0C store expands as a read-modify-write (`and` with a HI pseudo set to 0, then SI 34 = that 0); CSE then
 * substitutes (subreg:HI SI 34), the long-lived zero, where the ROM kept the HI pseudo.
 * Round 4: a u16 id (id = 0; l.x0C = id; ... l.x0C = id + 1) gives 6 lines (movs r4 before mov rX, sp); a zero variable set at the top: much worse. */
#include "player.h"

/* a layer/sprite description passed to sub_08055FB8 (0x50 bytes) */
struct SceneLayer {
    const void *x00;
    const void *x04;
    const void *x08;
    u16 x0C;
    u8 pad0E[2];
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    u8 pad28[0xC];
    u16 x34;
    u16 x36;
    u8 x38;
    u8 pad39;
    u16 x3A;
    u32 x3C;
    u16 x40;
    u16 x42;
    u16 x44;
    u8 pad46[2];
    u32 x48;
    u32 x4C;
};

struct Unk080572E0 {
    u16 x00;
    u16 x02;
    u32 x04;
    u32 x08;
    u32 x0C;
};

struct Unk080565C0 {
    u32 x00;
    u16 x04;
    u8 x06;
    u8 x07;
    u32 x08;
    u32 x0C;
    u8 pad10[0xC];
};

struct Unk080572B8 {
    u32 x00;
    u8 pad04[0x30];
};

extern s32 gUnk_03001BE8;
extern const u8 gUnk_082EB2B0[];
extern const u8 gUnk_082EB2B8[];
extern const u8 gUnk_082EB244[];
extern const u8 gUnk_080C83A8[];
extern const u8 gUnk_080C83B0[];
extern const u8 gUnk_080C833C[];

void sub_08029E7C(void);
void sub_08055FB8(struct SceneLayer *);
void sub_080572E0(struct Unk080572E0 *);
void sub_080565C0(struct Unk080565C0 *);
void sub_080572B8(struct Unk080572B8 *);

void sub_08053A70(void)
{
    struct SceneLayer l;
    struct Unk080572E0 a;
    struct Unk080565C0 b;
    struct Unk080572B8 c;

    if (gUnk_03001BE8 == 3)
        sub_08029E7C();

    l.x00 = gUnk_082EB2B0;
    l.x04 = gUnk_082EB2B8;
    l.x08 = gUnk_082EB244;
    l.x0C = 0;
    l.x10 = 0x4800;
    l.x14 = 0x3000;
    l.x18 = 0;
    l.x1C = 0;
    l.x20 = 0;
    l.x24 = 0;
    l.x34 = 0x40;
    l.x36 = 0x20;
    l.x38 = 6;
    l.x3A = 3;
    l.x3C = 0x40;
    l.x40 = 0x20;
    l.x42 = 0x400;
    l.x44 = 0x100;
    l.x48 = 0;
    l.x4C = 0x5A;
    sub_08055FB8(&l);

    l.x00 = gUnk_080C83A8;
    l.x04 = gUnk_080C83B0;
    l.x08 = gUnk_080C833C;
    l.x0C = 1;
    l.x10 = 0x4800;
    l.x14 = 0x3000;
    l.x18 = 0;
    l.x1C = 0;
    l.x20 = 0;
    l.x24 = 0;
    l.x34 = 0x20;
    l.x36 = 0x20;
    l.x38 = 6;
    l.x3A = 3;
    l.x3C = 0x40;
    l.x40 = 0x10;
    l.x42 = 0x200;
    l.x44 = 0x80;
    l.x48 = 0;
    l.x4C = 0x5A;
    sub_08055FB8(&l);

    a.x00 = 0;
    a.x02 = 0;
    a.x04 = 10;
    a.x08 = 2;
    a.x0C = 0;
    sub_080572E0(&a);

    b.x00 = 0x5A;
    b.x04 = 0;
    b.x06 = 0;
    b.x07 = 0xB;
    b.x08 = 10;
    b.x0C = 0x5A;
    sub_080565C0(&b);

    c.x00 = 0x5A;
    sub_080572B8(&c);
}
