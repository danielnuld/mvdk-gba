#include "global.h"

struct Ent { u8 pad[0xC]; u16 idx; u8 f0E : 7; u8 f0E7 : 1; u8 f0F; };
struct Obj { u8 pad[0xA]; u8 xA; u8 pad2[4]; u8 xF; };
struct Tab { u8 pad[0x108]; struct Obj *o[1]; };
extern u8 *gUnk_0807820C;
extern struct Tab *gUnk_08078210;
extern s32 gUnk_030009C0;
void sub_08005958();
void sub_08005C1C();

void sub_08005EE4(void)
{
    u16 *p;
    s32 x;
    s32 y;

    p = (u16 *)(gUnk_0807820C + 0x600C);
    if (gUnk_030009C0 == 0xD || gUnk_030009C0 == 5) {
        for (y = 0; y < 0x40; y++) {
            for (x = 0; x < 0x40; x++, p++) {
                if (*p != 0) {
                    u8 *b = gUnk_0807820C; struct Ent *e = (struct Ent *)(b + (*p - 1) * 4);
                    u32 v = e->idx - 1;
                    if (!(v & 0x8000)) {
                        struct Obj *o = gUnk_08078210->o[v];
                        if (e->f0E == x && e->f0F == y && o->xA == 1) {
                            if (o->xF == 0)
                                sub_08005958(v, &p, &x, y);
                            else
                                sub_08005C1C(v, &p, &x, y);
                        }
                    }
                }
            }
        }
    }
}
