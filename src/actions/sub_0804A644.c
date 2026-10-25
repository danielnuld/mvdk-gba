#include "player.h"

/* the object's action list (x84) */
struct ActionList {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad_03[0xE];
    u8 x11;
    u8 x12;
};

struct AnimFrame {
    u8 pad_00[0xC];
    u8 *x0C;
};

/* an animation entry of the table passed to sub_0804A644 (0x38 bytes) */
struct AnimEntry {
    struct ActionList *x00;  /* -> x84 */
    struct AnimFrame *x04;   /* frames -> x88 */
    struct OamData *x08;     /* OAM template -> x8C, copied to oam */
    u32 x0C;                 /* -> x94 */
    u16 x10;                 /* -> x56 */
    u16 x12;                 /* -> x5A */
    u8 x14;                  /* -> x58 */
    u8 x15;                  /* frame count -> x03 */
    u8 pad_16[0x2];
    u8 x18;                  /* -> list x11 */
    u8 x19;                  /* -> list x12 */
    u8 pad_1A[0x12];
    void (*x2C)(struct Player *);  /* called after the switch */
    u8 pad_30[0x8];
};

struct Player *sub_08040F30(s16 slot);
void sub_0804A424(struct Player *p);

/* sets animation anim of the table (facing: x40 and the OAM h-flip; OAM palette) */
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct AnimEntry *table)
{
    struct Player *self = sub_08040F30(p->x3D);
    struct AnimEntry *e;

    p->x04 = anim;
    e = &table[p->x04];
    *(struct AnimEntry **)&self->xA0 = e;
    p->oam = *e->x08;
    p->oam.paletteNum = palette;
    if (flip == 0) {
        p->x40 = 0;
        p->oam.hFlip = 0;
    } else {
        p->x40 = 1;
        p->oam.hFlip = 1;
    }
    p->x88 = (u32)e->x04;
    p->x94 = e->x0C;
    p->x8C = (u32)e->x08;
    p->x84 = (u32)e->x00;
    if (p->x00 == 0xC || p->x00 == 0x16) {
        ((struct ActionList *)p->x84)->x01 = e->x04->x0C[0xB];
        ((struct ActionList *)p->x84)->x02 = *(u16 *)&((struct AnimFrame *)p->x88)->x0C[0xA];
    }
    p->x03 = e->x15;
    p->x56 = e->x10;
    p->x58 = e->x14;
    p->x5A = e->x12;
    e->x00->x11 = e->x18;
    e->x00->x12 = e->x19;
    sub_0804A424(p);
    if (((struct AnimEntry *)self->xA0)->x2C)
        ((struct AnimEntry *)self->xA0)->x2C(p);
}
