#include "obj20.h"

extern u32 gUnk_03001A1C;
extern s16 gUnk_03001D58;
extern s16 gUnk_03001D5C;
extern s16 gUnk_03001D64;
extern s16 gUnk_03001D68;

void sub_08069DD8(struct Player *o)
{
    if (o->x00 == 0x87) {
        if (gUnk_03001A1C & 0x20000000) return;
        gUnk_030006E4->x1AC++;
        {
            s16 *a = &gUnk_03001D64;
            struct World *w = gUnk_030006E4;
            *a = (w->x108 * 0x100 - o->x) >> 5;
            gUnk_03001D68 = -((w->x10A * 0x100 - o->y) >> 5);
            sub_0804A748((u8 *)w + 0x18, o, 0xE, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
        }
    } else {
        if (gUnk_03001A1C & 0x20000000) return;
        gUnk_030006E4->x1AD++;
        {
            s16 *a = &gUnk_03001D58;
            struct World *w = gUnk_030006E4;
            *a = -((w->x10C * 0x100 - o->x) >> 5);
            gUnk_03001D5C = -((w->x10E * 0x100 - o->y) >> 5);
            sub_0804A748((u8 *)w + 0x18, o, 0xF, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
        }
    }
}
