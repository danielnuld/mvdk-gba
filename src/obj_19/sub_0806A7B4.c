#include "obj19ctx.h"

static inline struct Obj19Script *Row(void)
{
    u32 b = (u32)gUnk_086651C4;
    s32 d = 7 - gUnk_030006E4->x00->x34;

    return (struct Obj19Script *)((gUnk_030006E4->x1B6 * 7 + d) * sizeof(struct Obj19Script) + b);
}

void sub_0806A7B4(struct Player *o)
{
    if (sub_0806AD94(o) == 0 && (o->x0C & 1)) {
        sub_0804A748(&gUnk_030006E4->x18, o, 3, o->x40, gUnk_030006E4->x10, gUnk_086691BC);
        switch (Row()->x00[gUnk_030006E4->x1B3].x00) {
        case 0:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 8, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AC]);
            sub_08071990(0xAB, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 1:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 8, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AD]);
            sub_08071990(0xAB, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 2:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x10, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AC]);
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x10, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AD]);
            sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 3:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 8, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AC]);
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 8, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AD]);
            sub_08071990(0xAB, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 4:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x1C, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AC]);
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x1C, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AD]);
            sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 5:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x13, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AC]);
            sub_08071990(0xAB, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 6:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x13, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AD]);
            sub_08071990(0xAB, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 7:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x15, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AC]);
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x15, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AD]);
            sub_08071990(0xAB, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 8:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x18, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AC]);
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x18, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AD]);
            sub_08071990(0xAB, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 9:
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x1D, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AC]);
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x1D, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AD]);
            sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        case 10:
            gUnk_030006E4->x1B2++;
            if (gUnk_030006E4->x1B2 > 9)
                gUnk_030006E4->x1B2 = 0;
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x23, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AC]);
            sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x23, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                         gUnk_086660E0[gUnk_030006E4->x1AD]);
            sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
            break;
        }
        gUnk_030006E4->x1B3++;
        if (gUnk_030006E4->x1B3 >= Row()->x04)
            gUnk_030006E4->x1B3 = 0;
    }
}
