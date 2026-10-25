#include "player.h"

extern u16 *gUnk_03001A54;
extern struct Player *gUnk_0300193C;
extern struct Player *gUnk_030019AC;

void *sub_08034854(u32 size);
void sub_08034884(u32);
void sub_08041ED8(void);

/* allocates the 20 objects and the per-object table, then points the object pointers at slot 0 */
void sub_08040D50(void)
{
    gPlayer = sub_08034854(20 * sizeof(struct Player));
    gUnk_03001A54 = sub_08034854(0x50);
    sub_08041ED8();
    sub_08034884(1);
    gUnk_0300193C = gPlayer;
    gUnk_030019AC = gPlayer;
}
