/* NONMATCHING: only the first loop differs: ROM keeps the i<=6 test at the loop top (b back, buf address recomputed with add r3,sp,#4); we rotate it and hoist the buf address into r5 */
#include "global.h"

struct Cur {
    u8 pad[2];
    u16 x2;
};

struct Row {
    u8 pad[0x18];
};

struct Src {
    u8 pad[0x40];
    u32 x40;
};

extern struct Cur *gUnk_03000094;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u8 gUnk_03000EA0[];
extern s8 gUnk_03000084;
extern s8 gUnk_03000B80;
extern s8 gUnk_03000080;
extern s8 gUnk_03000081;
extern u8 gUnk_03000082;
extern s8 gUnk_03000BD4;
extern s8 gUnk_03000BD8;
extern struct Row gUnk_08078DE4[];
extern struct Row gUnk_08078C1C[];
extern struct Row gUnk_08078B74[];
extern u8 gUnk_080794A4[];
extern u8 gUnk_080794BC[];
extern u32 gUnk_03000074;
extern struct Src gUnk_087B8A08;
extern u16 gUnk_03000078;

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

void sub_0801A7D8(void);
void sub_08017FB8(void);
void sub_080180BC(void);
void sub_08019AF4(s8, s8);
void sub_08017600(s8, s8);
void sub_08019630(s8, s8);
void sub_080171C8(s8, s8);
void sub_08019F8C(s8, s8);
void sub_0801A2B8(s8, s8);
void sub_08017944(void);
void sub_08017ABC(s8, s8);
u8 sub_0800FE2C(u32, u32, u32, u8 *);
void sub_08018418(void *, u32);
u8 sub_080103C8(u32, u32);
void sub_080188E8(void *, u32);
void sub_08018998(void *);
void sub_08018A3C(void *);
void sub_0801A69C(void);
void sub_080179F8(void);
void sub_080174FC(s8, s8);
void sub_0801A5FC(void);
void sub_080181BC(void);
void sub_0801B174(void);

void sub_0801ADBC(void)
{
    u32 v;
    u32 b32;
    u8 i;
    s8 j;
    struct Cur *cur;

    v = 0xA0;
    DMA3_SET(&v, gUnk_03000EA0, 0x85000100);
    cur = gUnk_03000094;
    gUnk_03001930 = gUnk_0300192C = 0;
    cur->x2 = 0;
    gUnk_03000084 = 0;
    if (gUnk_03000B80 == 0)
        gUnk_03000080 = (gUnk_03000BD8 + 1) >> 1;
    else
        gUnk_03000080 = gUnk_03000BD8;
    sub_0801A7D8();
    sub_08017FB8();
    sub_080180BC();
    if (gUnk_03000082 == 2 || gUnk_03000082 == 3 || gUnk_03000082 == 5) {
        sub_08019AF4(gUnk_03000080, gUnk_03000BD4 - 1);
        sub_08017600(gUnk_03000080, gUnk_03000081 - 1);
    } else {
        sub_08019630(gUnk_03000080, gUnk_03000BD4);
        sub_080171C8(gUnk_03000080, gUnk_03000081);
    }
    if (gUnk_03000082 <= 1) {
        if (gUnk_03000BD4 != 6)
            sub_08019F8C(gUnk_03000080, gUnk_03000BD4);
    } else if (gUnk_03000082 == 2 || gUnk_03000082 == 3) {
        if (gUnk_03000BD4 != 7)
            sub_0801A2B8(gUnk_03000080, gUnk_03000BD4 - 1);
    }
    if (gUnk_03000082 == 2 || gUnk_03000082 == 3 || (s8)gUnk_03000082 == 5) {
        sub_08017944();
        sub_08017ABC(gUnk_03000080, gUnk_03000BD4);
        if (gUnk_03000081 <= 6) {
            i = 0;
            while (i <= 6) {
                if (sub_0800FE2C(1, (u8)(gUnk_03000081 - 1), i, (u8 *)&b32)) {
                    sub_08018418(&gUnk_08078DE4[i], 0xB);
                    i++;
                    continue;
                }
                break;
            }
            if (i >= 3 && i <= 5)
                sub_08018418(&gUnk_08078DE4[i], 0xB);
        }
        for (j = 1; j <= 6; j++) {
            if (j != gUnk_03000081 - 1 && !sub_080103C8(1, (u8)(j - 1)))
                sub_080188E8(&gUnk_08078C1C[j], (u8)j);
        }
        if (gUnk_03000081 > 0)
            sub_08018998(gUnk_080794A4);
        if (gUnk_03000081 <= 5) {
            if (sub_080103C8((u8)gUnk_03000B80, (u8)(gUnk_03000081 - 1)))
                sub_08018A3C(gUnk_080794BC);
        }
        if (gUnk_03000BD4 <= 6)
            sub_0801A69C();
    } else {
        sub_080179F8();
        sub_080174FC(gUnk_03000080, gUnk_03000BD4);
        sub_0801A5FC();
        for (j = 1; j <= 6; j++) {
            if (j != gUnk_03000081 && !sub_080103C8(0, (u8)(j - 1)))
                sub_080188E8(&gUnk_08078B74[j], (u8)j);
        }
        if (gUnk_03000081 > 0)
            sub_08018998(gUnk_080794A4);
        if (gUnk_03000081 <= 4) {
            if (sub_080103C8((u8)gUnk_03000B80, (u8)gUnk_03000081))
                sub_08018A3C(gUnk_080794BC);
        } else {
            sub_08018A3C(gUnk_080794BC);
        }
    }
    sub_080181BC();
    sub_0801B174();
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x84000100);
    DMA3_SET(gUnk_03000074, gUnk_087B8A08.x40, (gUnk_03000078 >> 1) | 0x80000000);
}
