#include "global.h"

extern u16 gKeysPressed;

void sub_08016260(void);
void sub_080161AC(void);

u32 sub_0801B224(void)
{
    if (gKeysPressed & 0x110) {
        sub_08016260();
    } else {
        if (!(gKeysPressed & 0x220))
            return 0;
        sub_080161AC();
    }
    return 1;
}
