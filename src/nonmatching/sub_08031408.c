/* NONMATCHING: the ROM recomputes (e>>24&15)*6 for each of the three table reads; ours CSEs it */
#include "global.h"

struct Map {
    s32 head;
    u8 pad[0x4008];
    u16 l0[0x1000];
};

extern struct Map *gUnk_0807820C;
extern s16 gUnk_0807DC70[][3];
extern u16 gUnk_03001720;
extern u16 gUnk_0300170C;

void sub_08031408(u32 *e)
{
    u16 *tiles = gUnk_0807820C->l0;
    u32 v = *e << 4;
    s32 dx = gUnk_0807DC70[v >> 28][1];
    s32 dy = gUnk_0807DC70[v >> 28][2];
    s32 x = ((u8 *)e)[0];
    s32 y = ((u8 *)e)[1];
    s32 idx = y * 64 + x;
    s32 w = (s16)gUnk_03001720 >> 3;
    s32 h = (s16)gUnk_0300170C >> 3;
    s32 n = 0;
    u16 *p;
    idx += gUnk_0807DC70[v >> 28][0];
    x += dx;
    y += dy;
    if (x >= 0 && x < w && y >= 0 && y < h) {
        p = tiles + idx;
        do {
            u32 t = *p;
            if (t != 0 && t != 0xF)
                break;
            n++;
            x += dx;
            y += dy;
            p += gUnk_0807DC70[v >> 28][0];
        } while (x >= 0 && x < w && y >= 0 && y < h);
    }
    ((u8 *)e)[2] = n;
}
