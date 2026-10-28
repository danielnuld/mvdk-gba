#include "player.h"

extern u8 gUnk_03001994;
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000800[];
extern u8 gUnk_03000806[];
extern u16 gUnk_0300080C[];
/* address loaded at each use (volatile asm: not hoisted out of the loop; a pseudo the add ties to) */
#define gUnk_0300080C ({ u16 *p_ = gUnk_0300080C; asm volatile("" : "+r"(p_)); p_; })
extern u16 gUnk_03000814[];
#define gUnk_03000814 ({ u16 *p_ = gUnk_03000814; asm volatile("" : "+r"(p_)); p_; })
extern u8 gUnk_0300081A[];
extern u8 gUnk_03001E40[];
extern struct Player *gPlayer;

s8 sub_08038DF4(u32, u32, u32, u16, u16, u32);

void sub_080703D4(void)
{
    u8 i;
    s32 m1;
    for (i = 0; i < gUnk_03001994; i++) {
        m1 = -1; asm("" : "+r"(m1));
        if (gUnk_03001A1C & 0x2000) {
            s32 t = gUnk_03000800[i] + 1;
            s32 slot;
            gUnk_03000800[i] = t;
            if (gUnk_03000806[i] && (u16)t != 0) {
                gUnk_03000806[i] = 0;
                gUnk_03000800[i] = 0;
                if (gUnk_0300081A[i])
                    slot = sub_08038DF4(0x14, 0xBB, 1, gUnk_0300080C[i] + 0xC, gUnk_03000814[i] + 6, 0);
                else
                    slot = sub_08038DF4(0x14, 0xBB, 0, gUnk_0300080C[i] + 2, gUnk_03000814[i] + 6, 0);
                if (slot == m1)
                    return;
                gPlayer[slot].x48 = i;
                gUnk_03001E40[i]++;
                asm("" :: "r"(i));
            } else if (gUnk_03000800[i] > 600 && (s8)gUnk_03001E40[i] < 2) {
                gUnk_03000800[i] = 0;
                if (gUnk_0300081A[i])
                    slot = sub_08038DF4(0x14, 0xBB, 1, gUnk_0300080C[i] + 0xC, gUnk_03000814[i] + 6, 0);
                else
                    slot = sub_08038DF4(0x14, 0xBB, 0, gUnk_0300080C[i] + 2, gUnk_03000814[i] + 6, 0);
                if (slot == m1)
                    return;
                asm("" :: "r"(m1));
                gPlayer[slot].x48 = i;
                gUnk_03001E40[i]++;
            }
        }
    }
}
