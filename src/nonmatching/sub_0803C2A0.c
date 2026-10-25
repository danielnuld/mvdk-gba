/* NONMATCHING: only register allocation differs at new = &gPlayer[id] after the sub_08038DF4 call: ROM loads gPlayer first and multiplies into the 0xB0 register (muls r0, r4, r0), ours copies id and multiplies into it (12 differing lines; new = gPlayer; new += id gives the ROM instruction order but other registers). */
#include "player.h"

struct C2A0Frame {
    u8 x00[0xC];
    u32 flags;
};

struct C2A0Unk {
    u8 x00[0x48];
    u32 x48;
};

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern struct C2A0Unk *gUnk_030019AC;
extern u8 gUnk_030019B0;
extern s8 gUnk_03001CF8[];

void sub_0803E128(s16 index, u16 frameNum);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08039B64(u8 index);
u8 sub_08038DF4(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void sub_08030E30(struct Box *box);

void sub_0803C2A0(struct Player *obj)
{
    s32 x, y, nx, ny;
    u8 id;
    struct Player *new;
    s16 *h;
    struct Box box;
    u8 i;

#define TOGGLE                                                \
    {                                                         \
        if (obj->oam.paletteNum == 4) {                       \
            obj->oam.paletteNum = 12;                         \
            sub_08071990(0x80, 8, 0x10, 0x40, 0, 0x80, 0);    \
        } else {                                              \
            obj->oam.paletteNum = 4;                          \
        }                                                     \
        obj->x92 = 0;                                         \
    }
    if (obj->x90 <= 120) {
        if (obj->x92 == 20)
            TOGGLE
    } else if (obj->x90 <= 240) {
        if (obj->x92 == 10)
            TOGGLE
    } else {
        if ((((struct C2A0Frame *)obj->x84)->flags & 0x4000) && gUnk_030019AC->x48 != obj->x3D
            && obj->x04 != 0x37 && obj->x04 != 0x38) {
            if ((s8)obj->x40 == 0) {
                if (obj->x04 != 0x29)
                    sub_0803E128(obj->x3D, 0x29);
            } else {
                if (obj->x04 != 0x2A)
                    sub_0803E128(obj->x3D, 0x2A);
            }
            obj->x60 |= 0x4000;
        }
        if (obj->x92 == 4)
            TOGGLE
    }
    obj->x92++;
    if (obj->x90 <= 0x1A3) {
        obj->x90++;
        return;
    }
    x = obj->x;
    y = obj->y;
    if (gUnk_030019AC->x48 == obj->x3D) {
        sub_08039B64(obj->x3D);
        gUnk_030019AC->x48 = id = sub_08038DF4(0xFF, 0xC1, 0, 0, 0, 0);
    } else {
        sub_08039B64(obj->x3D);
        id = sub_08038DF4(0xFF, 0xC1, 0, 0, 0, 0);
        sub_08071990(0x81, 8, 0x10, 0x40, 0, 0x80, 0);
    }
    new = &gPlayer[id];
    new->x = nx = x - 0x800;
    new->y = ny = y - 0x800;
    h = (s16 *)new->x64;
    box.left = nx + h[2];
    box.right = nx + h[3];
    box.top = ny + h[0];
    box.bottom = ny + h[1];
    sub_08030E30(&box);
    for (i = 0; i < gUnk_030019B0; i++) {
        if (gUnk_03001CF8[i] == obj->x3D) {
            gUnk_03001CF8[i] = -1;
            break;
        }
    }
}
