#include "player.h"

extern void (*gUnk_030009F4)(void);
extern void (*gUnk_030009F8)(void);
void sub_080572B4(void);
void sub_08057324(void);

void sub_08057294(void)
{
    gUnk_030009F4 = sub_080572B4;
    gUnk_030009F8 = sub_08057324;
}
