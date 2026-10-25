#include "player.h"

struct SortEntry {
    u16 a;
    u16 key;
    u16 c;
    u16 d;
};

struct Unk03000B90 {
    u8 pad_00[0x12];
    s16 x12;
    u8 pad_14[0xC];
    u32 x20;
};

extern s16 gUnk_03001724;
extern s16 gUnk_030012F4;
extern u32 gUnk_030019A0;
extern u32 gUnk_030009C0;
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_03001A38;
extern s8 gUnk_03000B80;
extern void (*gUnk_030009F8)(u32, u32, u32, u16 *);

void sub_0802B674(u32, u32, u32);
void sub_0802AA9C(u32, u32, u32);
void sub_0803CB28(struct SortEntry *, s16 *, s32, s32);
void sub_0803CA88(struct SortEntry *, s16);
void sub_0800CF44(u32, u16 *, u16 *);
void sub_08043750(u32, u16 *, u16 *);
void sub_08008EBC(u32);
void sub_0800F0A8(u32, u32, u32);
void sub_0800A810(u32, u32, u32);
void sub_0800CE44(u32, u32, u32);
void sub_0803CBCC(u32, u32, u32, u16 *);
void sub_0804170C(u32, u32, u32, u16 *);
void sub_08042188(u32);
void sub_08042B50(u32, u32, u32);
void sub_08058D30(u32, u32, u32);
void sub_0805B108(u32, u32, u32);
void sub_0805DB44(u32, u32, u32);
void sub_080609B0(u32, u32, u32);
void sub_080620DC(u32, u32, u32);
void sub_0806348C(u32, u32, u32);
void sub_08066DAC(u32, u32, u32);
void sub_0806C2C0(u32, u32, u32);
void sub_0803CE1C(struct Player *, u32, u32, u32, u16 *, struct SortEntry *);
void sub_0804ED2C(u32, u32, u32);
void sub_0805E0D0(u32, u32, u32);
void sub_0803D64C(struct Player *, u16 *, u16);
void sub_0800CAD4(u32);
void sub_0806C084(u32, u32, u32);
void sub_0806BF30(u32, u32, u32);

void sub_0803D248(s32 mode, u32 p1, u32 p2, u32 p3)
{
    struct SortEntry arr[20];
    s16 count;
    u16 a;
    u16 b;
    u16 c;
    s32 x, y;
    s16 i;
    struct SortEntry *e;

    c = 0;
    b = 0x8000;
    a = 0x400;
    x = gUnk_03001724;
    y = gUnk_030012F4;

    if ((gUnk_030019A0 & 0x200000) || gUnk_030009C0 == 0xE) {
        sub_0802B674(p1, p2, p3);
        return;
    }
    if (gUnk_030009C0 == 0x11) {
        sub_0802AA9C(p1, p2, p3);
        return;
    }

    sub_0803CB28(arr, &count, x << 8, y << 8);
    if (mode == 0)
        sub_0803CA88(arr, count);
    sub_0800CF44(p1, &a, &b);
    sub_08043750(p1, &a, &b);
    if (mode == 0)
        sub_08008EBC(p1);

    if (gUnk_030009C0 == 5)
        sub_0800F0A8(p1, p2, p3);
    else if (gUnk_030009C0 == 0xD)
        sub_0800A810(p1, p2, p3);

    if (gUnk_030009C0 != 2)
        sub_0800CE44(p1, p2, p3);
    if (gUnk_03000B90.x12 == 2)
        sub_0803CBCC(p1, p2, p3, &c);
    sub_0804170C(p1, p2, p3, &c);

    if (gUnk_03001A38 == 0) {
        sub_08042188(p1);
        if (gUnk_030009C0 == 5) {
            if (gUnk_03000B90.x20 & 1)
                sub_08042B50(p1, p2, p3);
        } else if (gUnk_03000B90.x20 & 1) {
            sub_08042B50(p1, p2, p3);
        } else if (gUnk_03000B80 == 1 && !(gUnk_03000B90.x20 & 2)) {
            sub_08042B50(p1, p2, p3);
        }
    }

    if (mode == 0) {
        if (gUnk_030009C0 != 5) {
            if (gUnk_03000B90.x20 & 2) {
                switch (gUnk_03000B90.x12) {
                case 0:
                    sub_08058D30(p1, p2, p3);
                    break;
                case 1:
                    sub_0805B108(p1, p2, p3);
                    break;
                case 2:
                    sub_0805DB44(p1, p2, p3);
                    break;
                case 3:
                    sub_080609B0(p1, p2, p3);
                    break;
                case 4:
                    sub_080620DC(p1, p2, p3);
                    break;
                case 5:
                    sub_0806348C(p1, p2, p3);
                    break;
                }
            } else if (gUnk_03000B80 == 4) {
                sub_08066DAC(p1, p2, p3);
            } else if (gUnk_03000B80 == 5) {
                sub_0806C2C0(p1, p2, p3);
            } else {
                goto call;
            }
        }
        if (gUnk_03000B80 != 5) {
        call:
            gUnk_030009F8(p1, p2, p3, &c);
        }
    }

    for (i = 0; i < count; i++) {
        struct Player *o = &gPlayer[arr[i].a];

        if (o->x99 != 0)
            sub_0803CE1C(o, p1, p2, p3, &c, &arr[i]);
    }

    if (gUnk_030009C0 == 5 || gUnk_030009C0 == 2) {
        if (gUnk_03000B90.x20 & 1)
            sub_0804ED2C(p1, p2, p3);
    } else if (gUnk_030019A0 & 0x10000000) {
        if ((gUnk_030019A0 & 1) && mode == 0)
            sub_0804ED2C(p1, p2, p3);
    } else if ((gUnk_03000B90.x20 & 1) && mode == 0) {
        sub_0804ED2C(p1, p2, p3);
    }

    if (gUnk_03000B90.x12 == 3 && (gUnk_03000B90.x20 & 2))
        sub_0805E0D0(p1, p2, p3);

    for (i = 0, e = arr; i < count; i++, e++) {
        if (c <= 0x1FF)
            sub_0803D64C(&gPlayer[e->a], &c, e->d);
    }

    if (mode <= 1)
        sub_0800CAD4(p1);
    if (gUnk_03000B80 == 5) {
        sub_0806C084(p1, p2, p3);
        gUnk_030009F8(p1, p2, p3, &c);
        sub_0806BF30(p1, p2, p3);
    }
}
