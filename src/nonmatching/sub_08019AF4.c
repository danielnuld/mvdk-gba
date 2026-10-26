/* NONMATCHING: loop 2 schedules the (s8)i sign-extension shifts apart (lsls early, asrs after the entry loads) and hoists (s8)n after the bound test; rest identical */
#include "global.h"

struct Ent {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
};

struct Pos {
    s32 x;
    s32 y;
};

extern struct Ent *gUnk_0300007C;
extern struct Pos gUnk_080789BC[];
extern s8 gUnk_03000082;
extern const u8 gUnk_08079354[];
extern const u8 gUnk_0807936C[];

void sub_08018E38(const u8 *t, s16 x, s16 y);
void sub_08018EE0(const u8 *t, s16 x, s16 y);

#define TAIL(CMP)                                                                                    \
        u8 m = gUnk_0300007C[i].x01;                                                                 \
        u8 fl = gUnk_0300007C[i].x00;                                                                \
        u8 same = 0;                                                                                 \
        if (CMP && gUnk_03000082 == 2)                                                               \
            same = 1;                                                                                \
        if (fl) {                                                                                    \
            if (same) {                                                                              \
                if ((m & 0xC0) == 0xC0)                                                              \
                    sub_08018E38(gUnk_08079354, gUnk_080789BC[j].x + 0x22, gUnk_080789BC[j].y - 8); \
            } else {                                                                                 \
                if ((m & 0xC0) == 0xC0)                                                              \
                    sub_08018EE0(gUnk_0807936C, gUnk_080789BC[j].x + 0x22, gUnk_080789BC[j].y - 8); \
            }                                                                                        \
        }

#define BODY1                                                                                        \
    {                                                                                                \
        s32 t = i << 24;                                                                             \
        u8 m = gUnk_0300007C[i].x01;                                                                 \
        u8 fl = gUnk_0300007C[i].x00;                                                                \
        u8 same = 0;                                                                                 \
        s32 j = t >> 24;                                                                                 \
        if (t == (n << 24) && gUnk_03000082 == 2)                                                    \
            same = 1;                                                                                \
        if (fl) {                                                                                    \
            if (same) {                                                                              \
                if ((m & 0xC0) == 0xC0)                                                              \
                    sub_08018E38(gUnk_08079354, gUnk_080789BC[j].x + 0x22, gUnk_080789BC[j].y - 8); \
            } else {                                                                                 \
                if ((m & 0xC0) == 0xC0)                                                              \
                    sub_08018EE0(gUnk_0807936C, gUnk_080789BC[j].x + 0x22, gUnk_080789BC[j].y - 8); \
            }                                                                                        \
        }                                                                                            \
    }

#define BODY2                                                                                        \
    {                                                                                                \
        s32 t = i << 24;                                                                                             \
        s32 j = t >> 24;                                                                               \
        s32 nn = (s8)n;                                                                                             \
        TAIL(j == nn)                                                                             \
    }

void sub_08019AF4(u8 n, s8 k)
{
    u8 i;

    if (k >= 0) {
        if (k > 5)
            return;
    }
    {
        for (i = 0; i < (s8)n; i++)
            BODY1
        BODY1
        i++;
        while (i <= 6) {
            BODY2
            i++;
        }
    }
}
