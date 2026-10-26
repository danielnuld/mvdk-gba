#include "player.h"

extern u8 gUnk_030019E8;
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000484[];
extern u8 gUnk_0300048A[];
extern u16 gUnk_03000490[];
extern u16 gUnk_03000498[];
extern u8 gUnk_0300049E[];
extern s8 gUnk_03001CF0[];

struct Unk03000B90 {
    u8 pad[0x12];
    s16 x12;
};
extern struct Unk03000B90 gUnk_03000B90;

u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);

void sub_0805B674(void)
{
    u8 i;

    for (i = 0; i < gUnk_030019E8; i++) {
        if (gUnk_03001A1C & 0x2000) {
            gUnk_03000484[i]++;
            if (gUnk_0300048A[i] != 0 && gUnk_03000484[i] != 0) {
                gUnk_0300048A[i] = 0;
                gUnk_03000484[i] = 0;
                if (gUnk_0300049E[i] != 0)
                    gUnk_03001CF0[i] = sub_08038DF4(0x14, 0x6E, 2, gUnk_03000490[i] + 2, gUnk_03000498[i] - 2, 0);
                else
                    gUnk_03001CF0[i] = sub_08038DF4(0x14, 0x6E, 0, gUnk_03000490[i] + 2, gUnk_03000498[i] - 2, 0);
            } else if (gUnk_03000484[i] > 0x5A0 && gUnk_03001CF0[i] == -1) {
                gUnk_03000484[i] = 0;
                if (gUnk_0300049E[i] != 0)
                    gUnk_03001CF0[i] = sub_08038DF4(0x14, 0x6E, 3, gUnk_03000490[i] + 2, gUnk_03000498[i] - 2, 0);
                else
                    gUnk_03001CF0[i] = sub_08038DF4(0x14, 0x6E, 1, gUnk_03000490[i] + 2, gUnk_03000498[i] - 2, 0);
            }
            /* both arms identical: jump2 cross-jumps them and leaves the x12 load dead */
            if (gUnk_03000B90.x12 == 2) {
                if (gPlayer[gUnk_03001CF0[i]].x04 == 0xB) {
                    gUnk_03001CF0[i] = -1;
                    return;
                }
            } else {
                if (gPlayer[gUnk_03001CF0[i]].x04 == 0xB) {
                    gUnk_03001CF0[i] = -1;
                    return;
                }
            }
        }
    }
}
