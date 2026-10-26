#include "global.h"

struct Sel {
    u8 pad[0x12];
    s16 x12;
};

struct Frame {
    u16 x00;
    u16 x02;
    u16 x04;
    u16 x06;
};

extern struct Sel gUnk_03000B90;
extern u8 gUnk_03000161;
extern u16 gUnk_030009E0;
extern u16 gUnk_03000162;
extern u8 gUnk_03000160;
extern u16 gUnk_03000164;
extern u8 gUnk_03001A30[];
extern struct Frame *gUnk_03000168;
extern u32 gUnk_0300015C;
extern u32 gUnk_03000D34;
extern u16 gUnk_03000D38;

s32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_0802C31C(void);

void sub_0802C540(void)
{
    u8 a, b, c, d, e, f;
    u32 idx;
    u16 sum;
    struct Frame *ent;
    u32 t;
    u32 x4;

    if (gUnk_03000B90.x12 == 2) {
        if (gUnk_03000161 == 1) {
            if (gUnk_030009E0 > gUnk_03000162)
                gUnk_030009E0--;
            else
                gUnk_03000161 = 0;
            sub_0802C31C();
            gUnk_0300015C++;
        } else if (gUnk_03000161 == 2) {
            if (gUnk_030009E0 < gUnk_03000162)
                gUnk_030009E0++;
            else
                gUnk_03000161 = 0;
            sub_0802C31C();
            gUnk_0300015C++;
        } else {
            idx = gUnk_03000160;
            if (idx >= gUnk_03000164) {
                gUnk_0300015C++;
                return;
            }
            sum = (a = gUnk_03001A30[0]) + (b = gUnk_03001A30[1]) + (c = gUnk_03001A30[2]) + (d = gUnk_03001A30[3]) + (e = gUnk_03001A30[4]) + (f = gUnk_03001A30[5]);
            {
                u32 base = (u32)gUnk_03000168;

                ent = (struct Frame *)(idx * sizeof(struct Frame) + base);
            }
            t = ent->x00;
            if (t != 0 || (s32)(gUnk_0300015C - gUnk_03000D34) < ent->x04) {
                if (t != 1)
                    goto call;
                x4 = ent->x04;
                if (x4 == 4 && (a != 0 || d != 0))
                    goto act;
                if (x4 == 5 && (b != 0 || e != 0))
                    goto act;
                if (x4 == 6 && (c != 0 || f != 0))
                    goto act;
                if (x4 == 1 && sum != 0)
                    goto act;
                if (x4 == 2 && sum > 1)
                    goto act;
                if (x4 == 3 && sum > 2)
                    goto act;
                goto call;
            }
        act:
            gUnk_03000162 = gUnk_03000168[gUnk_03000160].x02;
            if (gUnk_03000168[gUnk_03000160].x02 < gUnk_030009E0)
                gUnk_03000161 = 1;
            else
                gUnk_03000161 = 2;
            if (gUnk_03000168[gUnk_03000160].x06 != 0) {
                gUnk_03000D38 = 0;
                sub_08071990(0x6E, 8, 0x10, 0x40, 0, 0x80, 0);
            }
            gUnk_03000160++;
            gUnk_03000D34 = gUnk_0300015C;
        call:
            sub_0802C31C();
            gUnk_0300015C++;
        }
    }
}
