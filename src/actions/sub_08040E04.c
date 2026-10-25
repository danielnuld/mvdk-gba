#include "player.h"

u16 sub_08040E04(u8 id)
{
    return *(u16 *)&gPlayer[id];
}
