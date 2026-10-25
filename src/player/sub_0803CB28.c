#include "player.h"

struct CB28Entry {
    s16 index;
    s16 value;
    u16 type;
    u16 pad;
};

void sub_0803CB28(struct CB28Entry *out, s16 *count, u32 unused, s32 y)
{
    struct Player *obj = gPlayer;
    s16 n = 0;
    s16 i;

    for (i = 0; i < 20; i++, obj++) {
        if (obj->x98 != 0 && obj->x99 != 0 && (u32)(obj->y - y + 0x4000) <= 0x107FF) {
            out[n].index = i;
            out[n].type = obj->x00;
            if (obj->x00 == 7 || obj->x00 == 9) {
                if (obj->x04 == 14)
                    out[n].value = 0;
                else
                    out[n].value = 5;
            } else {
                out[n].value = ((s8 *)obj->x84)[0x13];
            }
            n++;
        }
    }
    *count = n;
}
