#include "player.h"

/* an animation frame (0x24 bytes): +1 duration, +8 flags (4 = loop) */
struct EffFrame {
    u8 x00;
    u8 duration;
    u8 pad_02[6];
    u32 flags;
    u8 pad_0C[0x18];
};

struct Effect {
    u8 pad_00[2];
    u8 frame;  /* +02 */
    u8 count;  /* +03 */
    u8 pad_04[8];
    u8 flags;  /* +0C: 8 = set 4 at the end; 1 = animation ended */
    u8 pad_0D[0x1F];
    u8 timer;  /* +2C */
    u8 pad_2D[0xB];
    u32 x38;   /* 0x40000000 = frozen */
    u8 pad_3C[0x10];
    struct EffFrame *frames;  /* +4C */
};

/* advances an effect's animation by one frame */
void sub_08041550(struct Effect *e)
{
    if (--e->timer == 0) {
        if (!(e->x38 & 0x40000000))
            e->frame++;
        if (e->frame >= e->count) {
            if (e->flags & 8)
                e->flags |= 4;
            if (e->frames->flags & 4)
                e->frame = 0;
            else
                e->frame = e->count - 1;
            e->flags |= 1;
        }
        e->timer = e->frames[e->frame].duration;
    }
}
