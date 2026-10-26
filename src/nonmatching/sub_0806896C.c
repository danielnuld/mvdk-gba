/* NONMATCHING: one instruction placed differently: the ROM sets the shared 0 of the sub_08071990 args
 * (movs r3, #0) between the asrs and the strh of the first global store of each arm; z = 0 before the stores puts it
 * first, z = 0 after the first store puts it after the strh. Tried: no z (literal 0s: worse), z at the top, inside the
 * x04 test, u8/u16/s32 z, a temp for the stored value, z = 0 inside the rhs ((e) op (z = 0), comma forms): the
 * z = 0 insn is emitted before the rhs either way, or the address load moves. */
#include "player.h"

struct Res {
    u8 pad_00[0x11];
    u8 x11;
    u8 pad_12[0x19A];
    u8 x1AC;
    u8 x1AD;
};

extern s16 gUnk_03001D64;
extern s16 gUnk_03001D68;
extern s16 gUnk_03001D58;
extern s16 gUnk_03001D5C;
extern struct Res *gUnk_030006E4;
extern u8 gUnk_086660E0[];

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A748(void *r, struct Player *p, s32 id, s32 flip, s32 pal, void *table);

#define SPAWN(id, f) \
    sub_0804A748((u8 *)gUnk_030006E4 + 0x18, o, id, (u8)o->x40, gUnk_030006E4->x11, gUnk_086660E0 + gUnk_030006E4->f * 0xAF0)

void sub_0806896C(struct Player *o)
{
    u32 z;

    if (o->x54 == 0x1E) {
        if (o->x00 == 0x87) {
            z = 0;
            gUnk_03001D64 = (0x2800 - o->x) >> 6;
            gUnk_03001D68 = -((0x6000 - o->y) >> 6);
            if (o->x04 == 0x20) {
                sub_08071990(0xAE, 8, 0x10, 0x40, z, 0x80, z);
                SPAWN(0x21, x1AC);
            } else {
                sub_08071990(0xAD, 8, 0x10, 0x40, z, 0x80, z);
                SPAWN(0xC, x1AC);
            }
        } else {
            z = 0;
            gUnk_03001D58 = -((0xA800 - o->x) >> 6);
            gUnk_03001D5C = -((0x6000 - o->y) >> 6);
            if (o->x04 == 0x20) {
                sub_08071990(0xAE, 8, 0x10, 0x40, z, 0x80, z);
                SPAWN(0x21, x1AD);
            } else {
                sub_08071990(0xAD, 8, 0x10, 0x40, z, 0x80, z);
                SPAWN(0xD, x1AD);
            }
        }
    }
}
