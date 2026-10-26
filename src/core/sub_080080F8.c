#include "global.h"

struct Unk03000B90 {
    u8 pad00[0xC];
    void (*fn)(void);
    s16 x10;
    s16 x12;
};

extern u32 gUnk_03001938;
extern u16 gKeysPressed;
extern u16 gKeysHeld;
extern s32 gUnk_030009C4;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A00;
extern u32 gUnk_03000034;
extern u32 gUnk_03000038;
extern u32 gUnk_0300003C;
extern s8 gUnk_03000B58;
extern s8 gUnk_03000B74;
extern s32 gUnk_0300002C;
extern u8 gUnk_030009D0;
extern struct Unk03000B90 gUnk_03000B90;

void sub_08029C20(void);
void sub_080331FC(void);
void sub_08038414(u32, u32);
void sub_08039C44(void);
void sub_080070E8(u32, u32);
void sub_08007544(void);
void sub_0802BAA0(void);
void sub_0802CF78(void);
void sub_08030F50(void);
void sub_08031C1C(void);
void sub_080315A4(void);
void sub_0802C540(void);
void sub_0802C9D8(void);
void sub_0802BEA4(u32);
void sub_0802BE50(void);
void sub_0801B310(void);

void sub_080080F8(void)
{
    u8 r5;
    u32 cur, prev, changed, pressed;
    u32 *pn;

    sub_08029C20();
    sub_080331FC();
    if (!(gUnk_03001938 & 0x800)) {
        sub_08038414(gKeysPressed, gKeysHeld);
        sub_08039C44();
        if (gUnk_030009C4 == 0x21)
            return;
    }
    r5 = 0;
    cur = gUnk_03001A1C;
    if (!(cur & 0x1B00))
        r5 = 1;
    gUnk_03001A00 = r5;
    pn = &gUnk_03000038;
    prev = gUnk_03000034;
    changed = prev ^ cur;
    pressed = changed & cur;
    *pn = pressed;
    gUnk_0300003C = changed & prev;
    if (pressed & 0x40000000) {
        s8 *q = &gUnk_03000B58;
        gUnk_03000B74 = 0;
        *q = 0;
        sub_080070E8(7, 1);
    } else {
        s32 v = gUnk_0300002C;
        if (v < 0) {
            sub_08007544();
        } else if (v > 0) {
            gUnk_0300002C = v - 1;
        } else {
            sub_080070E8(7, 1);
        }
    }
    gUnk_03000034 = gUnk_03001A1C;
    sub_0802BAA0();
    sub_0802CF78();
    sub_08030F50();
    sub_08031C1C();
    sub_080315A4();
    sub_0802C540();
    if (gUnk_030009D0 & 0x18)
        sub_0802C9D8();
    gUnk_03000B90.fn();
    if (gUnk_03000B90.x12 == 2) {
        sub_0802BEA4(gUnk_03001A00);
    } else if (r5) {
        sub_0802BE50();
    }
    sub_0801B310();
}
