#include "global.h"

struct Cnt {
    u8 pad[0x34];
    s8 x34;
};

struct Bar {
    u8 pad[0x82];
    u16 x82[6];
    u16 x8E[7];
    s32 x9C[6];
};

/* The x82 store goes through a one-field struct at an integer address: the sum comes out as (i << 1) + (b + 0x82)
   like the ROM (b->x82[i] puts the base first), the constant in a variable keeps fold from reassociating it, and the
   struct keeps the store alias-set-free so the second polynomial reloads *e as the ROM does. */
struct SH { u16 h; };
extern struct Cnt *gUnk_030019AC;
extern struct Bar gUnk_03000A10;
extern s32 gUnk_03000B6C;
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000A9E[];

void sub_08008DA0(void)
{
    u8 i;
    s32 k;
    s32 t, u;
    struct Bar *b;
    u32 *pa;
    s32 *pb;
    s32 c;

    do { k = 0x60; } while (0);
    do { do { do { do { do { do { i = 0; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    { struct Cnt **pp = &gUnk_030019AC; asm("" : "+r"(pp));
    if (i < (*pp)->x34) {
        b = &gUnk_03000A10;
        asm("" :: "r"(pp));
        asm("" :: "r"(b));
        c = 0x100;
        asm("" : "+r"(c));
        pb = &gUnk_03000B6C;
        asm("" : "+r"(pb));
        pa = &gUnk_03001A1C;
        asm("" : "+r"(pa));
        do {
            s32 *p;
            s32 *e;
            u32 o = i << 2;
            p = b->x9C;
            e = (s32 *)(o + (u32)p);
            if (*e <= c) {
                t = *e;
                do { u32 off = 0x82; ((struct SH *)((i << 1) + ((u32)b + off)))->h = ({ u = c - t; (u * u * k + (u + u) * t * 0x97 + t * t * 0x97) >> 16; }); } while (0);
                gUnk_03000A9E[i] = ({ s32 v; t = *e; v = c - t; ((v * v + (v + v) * t) * 16 + t * t) >> 16; });
                *e += 3;
                if (*e > c) {
                    if (i == 5)
                        do { *pb += 0x1388; } while (0);
                    else
                        do { *pb += 1000; } while (0);
                    if (i == gUnk_030019AC->x34 - 1)
                        *pa |= 0x4300;
                }
            }
            k -= 13;
        } while (++i < gUnk_030019AC->x34);
    }
    }
}
