#include "global.h"
struct FxFrame { u8 x00; u8 dur; u8 pad[0x22]; };
struct FxDesc { u8 pad_00[0x10]; struct FxFrame *frames; u8 pad_14[8]; u8 count; u8 pad_1d; u16 flags; };
struct Fx { struct FxDesc *desc; u8 frame; u8 timer; u8 x06; u8 flags; };
u8 sub_0806F7D4(struct Fx *f)
{
    u8 t;
    t = --f->timer;
    if (t == 0) {
        f->frame++;
        if (f->frame >= f->desc->count) {
            if (f->desc->flags & 0x100)
                f->frame = 0;
            else
                f->frame = f->desc->count - 1;
            if (f->desc->flags & 0x20)
                return 1;
        }
        f->timer = f->desc->frames[f->frame].dur;
    }
    return 0;
}
