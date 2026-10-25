#include "player.h"

extern u32 gUnk_03001A1C;
extern u32 gUnk_03001958;
extern u16 *gUnk_03001A54;

u8 sub_0804658C(struct Player *p)
{
    struct Player *o;
    u8 id;

    if (p->x4C != -1 && (p->x5C & 0xF)) {
        o = &gPlayer[p->x4C];
        if ((o->x5C & 0x40000) && !(gUnk_03001A1C & 0x50) && (gUnk_03001A1C & 5) != 1) {
            id = o->x3D;
            if (id != gUnk_03001958) {
                gUnk_03001958 = id;
                if (gUnk_03001A54[id] == 0)
                    gUnk_03001A54[id] = 0x1E0;
            }
            gUnk_03001A1C = (gUnk_03001A1C & ~7) | 1;
            return 1;
        }
    }
    return 0;
}
