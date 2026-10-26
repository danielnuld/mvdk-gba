#include "global.h"

struct FxDesc {
    u8 pad_00[0x1e];
    u16 flags;
    u8 pad_20[2];
    u8 count;
    u8 pad_23;
    s16 *tx;
    s16 *ty;
};

struct Fx {
    struct FxDesc *desc;
    u8 frame;
    u8 timer;
    u8 x06;
    u8 flags;
    u16 x08;
    s32 x;
    s32 y;
};

u8 sub_0806F834(struct Fx *f)
{
    struct FxDesc *d = f->desc;
    if (d->count != 0) {
        f->x += d->tx[f->x06];
        f->y -= d->ty[f->x06];
        f->x06++;
        if (f->x06 >= d->count) {
            f->x06 = d->count - 1;
            if (d->flags & 0x40)
                return 1;
        }
    }
    return 0;
}
