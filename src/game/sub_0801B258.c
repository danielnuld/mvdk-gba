#include "global.h"

extern u16 gKeysPressed;

void sub_08016654(void);
void sub_080163F4(void);

u32 sub_0801B258(void)
{
    if (gKeysPressed & 0x110) {
        sub_08016654();
        return 1;
    }
    if (gKeysPressed & 0x220) {
        sub_080163F4();
        return 1;
    }
}
