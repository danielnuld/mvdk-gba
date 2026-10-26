/* NONMATCHING: the u8 parameter of D() stops CSE so dir*6 is recomputed per read, as in the ROM, and keeps the table
   load first; left: n and the doubled step swap r2/r3 */
#include "global.h"
struct Map { s32 head; u8 pad[0x4008]; u16 l0[0x1000]; };
struct E { u32 x:8; u32 y:8; u32 n:8; u32 dir:4; };
extern struct Map *gUnk_0807820C;
extern s16 gUnk_0807DC70[][3];
extern u16 gUnk_03001720;
extern u16 gUnk_0300170C;
static inline u32 D(u8 k) { return k; }
void sub_08031408(struct E *e)
{
    u16 *tiles = gUnk_0807820C->l0;
    s32 dx = gUnk_0807DC70[D(e->dir)][1];
    s32 dy = gUnk_0807DC70[D(e->dir)][2];
    s32 x = e->x;
    s32 y = e->y;
    s32 idx = y * 64 + x;
    s32 w = (s16)gUnk_03001720 >> 3;
    s32 h = (s16)gUnk_0300170C >> 3;
    s16 step = gUnk_0807DC70[D(e->dir)][0];
    s32 n;
    u16 *p;
    idx += step;
    x += dx;
    y += dy;
    n = 0;
    if (x >= 0 && x < w && y >= 0 && y < h) {
        p = tiles + idx;
        do {
            u32 t = *p;
            if (t != 0 && t != 0xF)
                break;
            n++;
            x += dx;
            y += dy;
            p += step;
        } while (x >= 0 && x < w && y >= 0 && y < h);
    }
    e->n = n;
}
