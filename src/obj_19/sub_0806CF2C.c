#include "player.h"

extern void (*gUnk_030009F4)(void);
extern void (*gUnk_030009F8)(void);
extern void (*gUnk_03000A00)(void);

void sub_08055AE4(void);
void sub_0806B6B0(void);
void sub_0806B960(void);
void sub_0806CF64(void);

void sub_0806CF2C(void)
{
    void (*f)(void);
    sub_08055AE4();
    gUnk_030009F4 = f = sub_0806B6B0;
    gUnk_030009F8 = sub_0806B960;
    gUnk_03000A00 = sub_0806CF64;
    f();
}
