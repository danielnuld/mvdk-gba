#include "player.h"

struct Desc {
    u8 x00;
    u8 x01;
    u8 x02;
};

extern struct Player *gUnk_03001C78;
extern struct Player *gUnk_030019AC;
extern s16 gUnk_03000444;
extern u8 gUnk_030009E8;
extern u8 gUnk_03000434;

void sub_080720AC(void);
void sub_0807204C(s32, s32, s32);

void sub_08059658(void)
{
    if ((gUnk_03001C78->y >> 8) + ((struct Desc *)gUnk_03001C78->x84)->x02
        == (gUnk_030019AC->y >> 8) + ((struct Desc *)gUnk_030019AC->x84)->x02) {
        if ((gUnk_03001C78->x >> 8) + ((struct Desc *)gUnk_03001C78->x84)->x01
            > (gUnk_030019AC->x >> 8) + ((struct Desc *)gUnk_030019AC->x84)->x01) {
            if (gUnk_03000444 == 0)
                return;
            gUnk_030009E8 = 0;
        } else {
            if (gUnk_03000444 != 0)
                return;
            gUnk_030009E8 = 0;
        }
        gUnk_03000434 = 2;
        sub_080720AC();
        sub_0807204C(0x16, 0x80, 0);
    } else {
        gUnk_030009E8 = 0;
        gUnk_03000434 = 2;
        sub_080720AC();
        sub_0807204C(0x16, 0x80, 0);
    }
}
