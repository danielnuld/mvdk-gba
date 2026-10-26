#include "global.h"

struct Unk0802D614 {
    u8 pad_00[6];
    u16 x06;
};

extern u16 gKeysPressed;
extern u16 gUnk_03001748;
extern struct Unk0802D614 *gUnk_030001C0;
extern u32 gUnk_030001B4;
extern u8 *gUnk_030001BC;
extern s32 gUnk_030001B8;
extern u32 gUnk_030001A8;
extern u8 *gUnk_030001AC;
extern s32 gUnk_030001B0;
extern u8 gUnk_0807C850[];
extern u8 *gUnk_0807CA94;

void sub_080331FC(void);
void sub_08029C20(void);
void sub_08038130(u32);
s32 sub_08038228(u32);
s32 sub_08038264(void);
void sub_08038280(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080070E8(u32, u32);
s32 sub_0802F12C(void *);
s32 sub_08031944(struct Unk0802D614 *);
void sub_08031978(struct Unk0802D614 *);
s32 sub_0802F090(void *);
void sub_0802F06C(void);
s32 sub_0802EF70(void *);
s32 sub_0802A370(u32, u8 *, u32);
s32 sub_08031C54(s32 *a, u8 *b);
void sub_0802ECC8(void);

static inline void SetResult(s32 r)
{
    gUnk_030001B8 = 0;
    if (r == -1) {
        gUnk_030001A8 = 4;
    } else if (r == 3) {
        gUnk_030001A8 = 5;
    } else {
        gUnk_030001A8 = 6;
        gUnk_030001AC = gUnk_0807C850 + r * 0x28;
        gUnk_030001B0 = 0;
    }
}

void sub_0802D6DC(void)
{
    s32 r;
    u8 *s;
    s32 n;

    sub_080331FC();
    sub_08029C20();
    sub_08038130(gUnk_030001A8 - 1 < 3);
    switch (gUnk_030001A8) {
    case 0:
        if (gKeysPressed & 9) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_030001A8 = 1;
            gUnk_030001B8 = 0;
        } else if (gKeysPressed & 2) {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x19, 0);
        }
        break;
    case 1:
        if (gUnk_030001B4 != 0) {
            sub_080070E8(0x19, 0);
        } else if (sub_08038228(1) != 0) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_030001A8 = 2;
        } else if (gKeysPressed & 2) {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x19, 0);
        } else if (gUnk_030001B8 <= 0x707) {
            gUnk_030001B8 += gUnk_03001748;
        } else {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            SetResult(1);
        }
        break;
    case 2:
        if (sub_08038228(1) == 0) {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            SetResult(2);
        } else if (gKeysPressed & 9) {
            gUnk_030001B8 = 0;
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_030001A8 = 3;
            sub_08038280();
        } else if (gKeysPressed & 2) {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x19, 0);
        }
        break;
    case 3:
        if (gKeysPressed & 2) {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x19, 0);
            break;
        }
        if (sub_08038228(1) == 0) {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            SetResult(2);
            break;
        }
        if (sub_08038228(2) == 0) {
            if (gUnk_030001B8 <= 0x707) {
                gUnk_030001B8 += gUnk_03001748;
            } else {
                sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
                SetResult(1);
                break;
            }
        } else {
            gUnk_030001B8 = 0;
        }
        if (sub_08038264() == 0)
            break;
        *gUnk_030001BC = 0;
        if (sub_0802F12C(gUnk_030001C0) == 0) {
            SetResult(0);
            break;
        } else {
            struct Unk0802D614 *p = gUnk_030001C0;
            if (p->x06 == 1) {
                if (sub_08031944(p) == 2) {
                    r = 6;
                } else if (sub_08031944(p) == 1) {
                    r = 7;
                } else {
                    sub_08031978(p);
                    r = 5;
                }
            } else {
                s32 t = sub_0802F090((u8 *)p + 0x10);
                r = -1;
                if (t != 0)
                    r = 3;
            }
        }
        SetResult(r);
        break;
    case 4:
        if (gKeysPressed & 9) {
            gUnk_030001A8 = 7;
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        break;
    case 5:
        if (gKeysPressed & 9) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x19, 0);
        }
        break;
    case 8:
        sub_0802F06C();
    case 7:
        n = sub_0802EF70(gUnk_030001C0) + 1;
        s = gUnk_030001BC;
        *s++ = 'e';
        *s++ = '-';
        if (n > 9)
            *s++ = '1';
        *s = n % 10 + '0';
        s[1] = 0;
        gUnk_030001A8 = 9;
        break;
    case 9:
        sub_0802A370(2, gUnk_0807CA94, 0x68);
        gUnk_030001A8 = 10;
        break;
    case 10: {
        u8 i = (gUnk_0807CA94 + *(s32 *)gUnk_0807CA94)[0x57];
        sub_0802A370(i + 3, gUnk_0807CA94 + (i * 0xC00 + 0x68), 0xC00);
        gUnk_030001A8 = 11;
        break;
    }
    case 13:
        sub_08031978(gUnk_030001C0);
        gUnk_030001A8 = 11;
        break;
    case 14:
        sub_08031978(0);
        gUnk_030001A8 = 11;
        break;
    case 11:
    case 12:
        sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
        sub_080070E8(0x19, 0);
        break;
    case 6:
    {
        s32 t = sub_08031C54(&gUnk_030001B0, gUnk_030001AC);
        if (t >= 0)
            gUnk_030001A8 = t;
        break;
    }
    }
    sub_0802ECC8();
}
