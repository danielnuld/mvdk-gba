#include "global.h"

struct Pos {
    s32 x;
    u8 pad[20];
};

struct Sel {
    u8 pad[0x10];
    s16 x10;
    s16 x12;
};

extern struct Sel gUnk_03000B90;
extern u32 gUnk_03000D7C;
extern u32 gUnk_030009C0;
extern struct Pos *gUnk_03000D78;
extern struct Pos *gUnk_0807C7A8[];
extern u8 gUnk_03000D80;
extern u8 *gUnk_03000D88;
extern u8 gUnk_0807C7C4[];
extern u8 gUnk_03000D74;
extern s8 gUnk_03000B80;
extern struct Pos *gUnk_0807C7CC[];
extern u8 gUnk_0807C804[];
extern struct Pos *gUnk_0807C814[];
extern u8 gUnk_0807C82C[];
extern struct Pos *gUnk_0807C834[];
extern u8 gUnk_0807C838[];
extern s32 gUnk_03000D64;
extern u16 gUnk_030009E0;
extern u8 gUnk_03000D84;
extern u16 gUnk_03000D68;
extern u8 gUnk_03000D90[];
extern u8 gUnk_03000D58[];

void sub_0802C7A4(void)
{
    s16 i;

    if (gUnk_03000B90.x12 == 2) {
        gUnk_03000D7C = 0;
        if (gUnk_030009C0 == 5) {
            gUnk_03000D78 = gUnk_0807C7A8[gUnk_03000B90.x10];
            gUnk_03000D80 = 0;
            gUnk_03000D88 = gUnk_0807C7C4;
            gUnk_03000D74 = gUnk_0807C7C4[gUnk_03000B90.x10];
        } else if (gUnk_03000B80 == 0 || gUnk_030009C0 == 2) {
            gUnk_03000D78 = gUnk_0807C7CC[gUnk_03000B90.x10];
            gUnk_03000D80 = 0;
            gUnk_03000D88 = gUnk_0807C804;
            gUnk_03000D74 = gUnk_0807C804[gUnk_03000B90.x10];
        } else if (gUnk_03000B80 == 1) {
            gUnk_03000D78 = gUnk_0807C814[gUnk_03000B90.x10];
            gUnk_03000D80 = 0;
            gUnk_03000D88 = gUnk_0807C82C;
            gUnk_03000D74 = gUnk_0807C82C[gUnk_03000B90.x10];
        } else {
            gUnk_03000D78 = gUnk_0807C834[0];
            gUnk_03000D80 = 0;
            gUnk_03000D88 = gUnk_0807C838;
            gUnk_03000D74 = gUnk_0807C838[0];
        }
        gUnk_03000D64 = (gUnk_030009E0 + 8) << 8;
        for (i = 0; i < gUnk_03000D74; i++) {
            gUnk_03000D90[i] = gUnk_03000D58[i] = 0;
        }
        gUnk_03000D84 = 0;
        gUnk_03000D68 = 0;
    }
}
