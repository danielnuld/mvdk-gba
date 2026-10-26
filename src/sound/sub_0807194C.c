#include "snd.h"

void sub_08071C00(void);

void sub_0807194C(void)
{
    if (gUnk_03001F10 != 0) {
        if (gUnk_03001F10->flags & 2) {
            gUnk_03001F10->flags &= 0xFC;
            gUnk_03001F10->x07 = gUnk_03001F10->x08;
        } else {
            gUnk_03001F10->flags |= 1;
            if (!(gUnk_03001F10->flags & 4))
                sub_08071C00();
        }
    }
}
