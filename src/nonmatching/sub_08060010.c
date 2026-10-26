/* NONMATCHING: only the scratch regs of the three `mov rX, sb` in the id-compare chain differ (r2..r4 vs r1..r3). Cause found: reload round-robin (reload1.c last_spill_reg). Our last reload before the chain is the gUnk_030005DE address in the else block (ldr r1, insn 1555: that pseudo is shared with the first if and spilled), so the chain starts at r2; in the ROM that ldr r1 cannot have been a reload (a block-local pseudo), the last reload being the `ldr r6` of the first if. Decl orders, chained/separate tx/ty stores, switch for id: no change */
#include "player.h"

struct Anim {
    u8 pad[0xE0];
};

extern u8 gUnk_03000680[];
extern struct Anim gUnk_08663488[];
extern s32 gUnk_03000550[];
extern s32 gUnk_03000560[];
extern s32 gUnk_03000570[];
extern s32 gUnk_03000580[];
extern u32 gUnk_03000590[];
extern s32 gUnk_030005A0[];
extern s32 gUnk_030005B0[];
extern s32 gUnk_030005C0[];
extern u8 gUnk_030005CC;
extern s32 gUnk_030005D8;
extern u16 gUnk_030005DE;
extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001D38;
extern s16 gUnk_08663464[];
extern s16 gUnk_08663444[];
extern s32 gUnk_08663174[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

#define HB(o) ((s16 *)(o)->x64)
#define CX(o) ((o)->x + HB(o)[2] + ((HB(o)[3] - HB(o)[2]) >> 1))
#define CY(o) ((o)->y + HB(o)[0] + ((HB(o)[1] - HB(o)[0]) >> 1))

void sub_08060010(struct Player *o)
{
    s32 id;
    s32 cx, cy, tx, ty;
    s32 dx, dy;
    s32 sx, sy;
    s32 vx, vy;
    u16 i;

    if (o->x00 == 0xB1)
        id = 0;
    else if (o->x00 == 0xB3)
        id = 1;
    else if (o->x00 == 0xB5)
        id = 2;

    cx = CX(o);
    cy = CY(o);

    if (gUnk_030005C0[id] != 0 && gUnk_030005DE == 0) {
        tx = gUnk_030005A0[id];
        ty = gUnk_030005B0[id];
        gUnk_030005C0[id]--;
    } else {
        gUnk_030005C0[id] = 0x3C;
        if (gUnk_030005DE == 0
            && ((gUnk_030005CC == 1 && id == 0) || (gUnk_030005CC == 2 && id == 1)
                || (gUnk_030005CC == 3 && id == 2))) {
            tx = gUnk_030005A0[id] = gUnk_030005D8;
        } else {
            tx = gUnk_030005A0[id] = CX(gUnk_030019AC);
        }
        ty = gUnk_030005B0[id] = CY(gUnk_030019AC);
    }

    if (cx < tx) {
        cx = tx - cx;
        sx = 1;
    } else {
        cx = cx - tx;
        sx = -1;
    }
    if (cy < ty) {
        dy = ty - cy;
        sy = 1;
    } else {
        dy = cy - ty;
        sy = -1;
    }

    vx = gUnk_08663464[0];
    vy = gUnk_08663464[16];
    for (i = 0; i < 15; i++) {
        if (dy < ((cx * gUnk_08663444[i + 1]) >> 8)) {
            vx = gUnk_08663464[15 - i];
            vy = gUnk_08663464[i];
            break;
        }
    }
    vx *= sx;
    vy *= sy;

    if (gUnk_030005DE != 0) {
        gUnk_03000550[id] -= vx;
        gUnk_03000560[id] -= vy;
    } else {
        gUnk_03000550[id] += vx;
        gUnk_03000560[id] += vy;
    }
    if (gUnk_03000550[id] > 0x100)
        gUnk_03000550[id] = 0x100;
    else if (gUnk_03000550[id] < -0x100)
        gUnk_03000550[id] = -0x100;
    if (gUnk_03000560[id] > 0x100)
        gUnk_03000560[id] = 0x100;
    else if (gUnk_03000560[id] < -0x100)
        gUnk_03000560[id] = -0x100;

    if (o->x40 == 0 && gUnk_03000550[id] > 0) {
        if (o->x04 == 0)
            sub_0804A644(o, 1, o->x40, gUnk_03000680[id], &gUnk_08663488[id]);
        else if (o->x04 == 2)
            sub_0804A644(o, 3, o->x40, gUnk_03000680[id], &gUnk_08663488[id]);
    } else if (o->x40 == 1 && gUnk_03000550[id] < 0) {
        if (o->x04 == 0)
            sub_0804A644(o, 1, o->x40, gUnk_03000680[id], &gUnk_08663488[id]);
        else if (o->x04 == 2)
            sub_0804A644(o, 3, o->x40, gUnk_03000680[id], &gUnk_08663488[id]);
    }

    gUnk_03000570[id] += (gUnk_03000550[id] >> 7) * (5 - *(s8 *)&gUnk_03001D38->x34);
    gUnk_03000580[id] += (gUnk_03000560[id] >> 7) * (5 - *(s8 *)&gUnk_03001D38->x34);
    if (gUnk_03000570[id] > (5 - *(s8 *)&gUnk_03001D38->x34) << 5)
        gUnk_03000570[id] = (5 - *(s8 *)&gUnk_03001D38->x34) << 5;
    else if (gUnk_03000570[id] < -((5 - *(s8 *)&gUnk_03001D38->x34) << 5))
        gUnk_03000570[id] = -((5 - *(s8 *)&gUnk_03001D38->x34) << 5);
    if (gUnk_03000580[id] > (5 - *(s8 *)&gUnk_03001D38->x34) << 5)
        gUnk_03000580[id] = (5 - *(s8 *)&gUnk_03001D38->x34) << 5;
    else if (gUnk_03000580[id] < -((5 - *(s8 *)&gUnk_03001D38->x34) << 5))
        gUnk_03000580[id] = -((5 - *(s8 *)&gUnk_03001D38->x34) << 5);

    o->x += gUnk_03000570[id];
    o->y += gUnk_03000580[id];
    if (gUnk_03000590[id] <= 0xB2) {
        o->y += gUnk_08663174[gUnk_03000590[id] + 1] - gUnk_08663174[gUnk_03000590[id]];
        gUnk_03000590[id]++;
    } else {
        o->y += gUnk_08663174[0] - gUnk_08663174[gUnk_03000590[id]];
        gUnk_03000590[id] = 0;
    }

    if (o->x > 0xC000) {
        o->x = 0xC000;
        gUnk_03000550[id] = 0;
        gUnk_03000570[id] = 0;
    } else if (o->x < 0x2000) {
        o->x = 0x2000;
        gUnk_03000550[id] = 0;
        gUnk_03000570[id] = 0;
    }
    if (o->y > 0x9000) {
        o->y = 0x9000;
        gUnk_03000560[id] = 0;
        gUnk_03000580[id] = 0;
        gUnk_03000590[id] = 0x87;
    } else if (o->y < -0x2000) {
        o->y = -0x2000;
        gUnk_03000560[id] = 0;
        gUnk_03000580[id] = 0;
        gUnk_03000590[id] = 0x2D;
    }
}
