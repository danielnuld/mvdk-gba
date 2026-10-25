#include "player.h"

extern s16 gUnk_03001724;
void sub_08071D28(s32 id, s32 pan, s32 c);

/* sound pan from an X position: screen x (camera gUnk_03001724) clamped to 0..240, then (x + 8) / 2 */
void sub_08040FC0(s32 id, s32 x)
{
    if (id != -1) {
        x = (x >> 8) - gUnk_03001724;
        if (x < 0)
            x = 0;
        if (x > 0xF0)
            x = 0xF0;
        x = (x + 8) >> 1;
        sub_08071D28(id, x, 0);
    }
}
