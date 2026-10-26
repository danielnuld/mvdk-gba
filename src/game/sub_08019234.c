#include "global.h"

struct Cnt {
    u8 pad0[0x1E];
    u16 x1E;
    u16 x20;
    u16 x22;
    u16 x24;
    u16 x26;
    u16 x28;
};

struct Pos {
    s32 x;
    s32 y;
};

extern struct Cnt *gUnk_03000094;
extern struct Pos gUnk_080789BC[];
extern struct Pos gUnk_0807897C[];
extern u8 gUnk_03000086;
extern u8 gUnk_03000087;
extern const u8 gUnk_080793B4[];
extern const u8 gUnk_08079414[];
extern const u8 gUnk_08079474[];
extern const u8 gUnk_08079384[];
extern const u8 gUnk_080793E4[];
extern const u8 gUnk_08079444[];
extern const u8 gUnk_080793CC[];
extern const u8 gUnk_0807942C[];
extern const u8 gUnk_0807948C[];
extern const u8 gUnk_0807939C[];
extern const u8 gUnk_080793FC[];
extern const u8 gUnk_0807945C[];

void sub_08018338(const u8 *t, u8 f, u16 frame, s16 x, s16 y);

void sub_08019234(u8 id, u8 flag, u8 mask)
{
    if (flag) {
        if (mask & 0x40) {
            sub_08018338(gUnk_080793B4, gUnk_03000086, gUnk_03000094->x1E, gUnk_080789BC[(s8)id].x + 3, gUnk_080789BC[(s8)id].y + 0x17);
            sub_08018338(gUnk_08079414, gUnk_03000087, gUnk_03000094->x20, gUnk_080789BC[(s8)id].x + 0xF, gUnk_080789BC[(s8)id].y + 0x17);
            sub_08018338(gUnk_08079474, gUnk_03000086, gUnk_03000094->x22, gUnk_080789BC[(s8)id].x + 0x1B, gUnk_080789BC[(s8)id].y + 0x17);
        } else {
            if (mask & 1)
                sub_08018338(gUnk_08079384, 0, gUnk_03000094->x24, gUnk_080789BC[(s8)id].x + 3, gUnk_080789BC[(s8)id].y + 0x17);
            if (mask & 2)
                sub_08018338(gUnk_080793E4, 0, gUnk_03000094->x26, gUnk_080789BC[(s8)id].x + 0xF, gUnk_080789BC[(s8)id].y + 0x17);
            if (mask & 4)
                sub_08018338(gUnk_08079444, 0, gUnk_03000094->x28, gUnk_080789BC[(s8)id].x + 0x1B, gUnk_080789BC[(s8)id].y + 0x17);
        }
    } else {
        if (mask & 0x40) {
            sub_08018338(gUnk_080793CC, 0, gUnk_03000094->x24, gUnk_080789BC[(s8)id].x + 3, gUnk_080789BC[(s8)id].y + 0x17);
            sub_08018338(gUnk_0807942C, 0, gUnk_03000094->x26, gUnk_080789BC[(s8)id].x + 0xF, gUnk_080789BC[(s8)id].y + 0x17);
            sub_08018338(gUnk_0807948C, 0, gUnk_03000094->x28, gUnk_080789BC[(s8)id].x + 0x1B, gUnk_080789BC[(s8)id].y + 0x17);
        } else {
            if (mask & 1)
                sub_08018338(gUnk_0807939C, 0, gUnk_03000094->x24, gUnk_080789BC[(s8)id].x + 3, gUnk_080789BC[(s8)id].y + 0x17);
            if (mask & 2)
                sub_08018338(gUnk_080793FC, 0, gUnk_03000094->x26, gUnk_080789BC[(s8)id].x + 0xF, gUnk_080789BC[(s8)id].y + 0x17);
            if (mask & 4)
                sub_08018338(gUnk_0807945C, 0, gUnk_03000094->x28, gUnk_080789BC[(s8)id].x + 0x1B, gUnk_0807897C[(s8)id].y + 0x17);
        }
    }
}
