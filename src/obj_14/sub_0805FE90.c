#include "player.h"

struct Cmd {
    u8 x00;
    u8 pad01;
    u16 x02;
    u8 pad04[0x24];
};

extern struct Player *gUnk_03001D10[];

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct Cmd *, u16);
void sub_0805FC7C(void);

void sub_0805FE90(void)
{
    struct Cmd c0;
    struct Cmd c1;

    if (gUnk_03001D10[1]->x00 == 0xB4) {
        if (gUnk_03001D10[1]->x04 == 0x31 || gUnk_03001D10[1]->x04 == 0x38) {
            struct Cmd *s = &c0;
            memset(s, 0, sizeof(*s));
            s->x02 = 0x34;
            sub_0803ED98(gUnk_03001D10[1], s, 0x34);
        } else if ((u16)(gUnk_03001D10[1]->x04 - 0x34) < 2) {
            struct Cmd *s = &c1;
            memset(s, 0, sizeof(*s));
            s->x02 = 0x38;
            sub_0803ED98(gUnk_03001D10[1], s, 0x38);
        }
    }
    sub_0805FC7C();
}
