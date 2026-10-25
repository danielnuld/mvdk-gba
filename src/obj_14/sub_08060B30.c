#include "player.h"

struct Anim {
    u8 pad[0xE0];
};

extern u8 gUnk_03000548;
extern struct Player *gUnk_03001D10[];
extern s32 gUnk_03000550[];
extern s32 gUnk_03000560[];
extern s32 gUnk_03000570[];
extern s32 gUnk_03000580[];
extern u32 gUnk_03000590[];
extern u16 gUnk_030005DE;
extern u8 gUnk_03000680[];
extern struct Anim gUnk_08663488[];

void sub_08039B64(u8 slot);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);
void sub_0804A644(struct Player *p, u16 anim, u32 flip, u8 palette, void *table);

#define BLK(i, bit, A, B)                                                          \
    if (gUnk_03000548 & bit) {                                                     \
        s32 x = gUnk_03001D10[i]->x;                                               \
        s32 y = gUnk_03001D10[i]->y;                                               \
        u32 f = (u8)gUnk_03001D10[i]->x40;                                            \
        if (gUnk_03001D10[i]->x00 == A) {                                          \
            sub_08039B64(gUnk_03001D10[i]->x3D);                                   \
            sub_08038DF4(0xFF, B, f, 0, 0, 0);                                     \
        } else if (gUnk_03001D10[i]->x00 == B) {                                   \
            sub_08039B64(gUnk_03001D10[i]->x3D);                                   \
            sub_08038DF4(0xFF, A, 0, 0, 0, 0);                                     \
            gUnk_03000550[i] = 0;                                                  \
            gUnk_03000560[i] = 0;                                                  \
            gUnk_03000570[i] = 0;                                                  \
            gUnk_03000580[i] = 0;                                                  \
            gUnk_03000590[i] = 0x87;                                               \
            if (gUnk_030005DE != 0)                                                \
                sub_0804A644(gUnk_03001D10[i], 2, f, gUnk_03000680[i], &gUnk_08663488[i]); \
            else                                                                   \
                sub_0804A644(gUnk_03001D10[i], 0, f, gUnk_03000680[i], &gUnk_08663488[i]); \
        }                                                                          \
        gUnk_03001D10[i]->x = x;                                                   \
        gUnk_03001D10[i]->y = y;                                                   \
    }

void sub_08060B30(void)
{
    BLK(0, 1, 0xB1, 0xB2)
    BLK(1, 2, 0xB3, 0xB4)
    BLK(2, 4, 0xB5, 0xB6)
    gUnk_03000548 = 0;
}
