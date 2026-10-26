#include "global.h"

struct Ent {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
};

struct Row {
    u8 pad[0x18];
};

extern struct Ent *gUnk_0300007C;
extern s8 gUnk_03000082;
extern struct Row gUnk_0807921C[];
extern struct Row gUnk_08078F4C[];
extern struct Row gUnk_080790B4[];

void sub_08019D0C(s8, s8, s8, u8, u8);
void sub_08018418(void *, s8);
void sub_08018528(void *, s8);
void sub_080185EC(void *, s8);
void sub_080186B0(void *, u8);
void sub_080187C0(void *, u8, u8);

void sub_0801A2B8(u8 a, u8 b)
{
    s8 n;
    s8 sel;
    u8 i;

    n = a;
    sel = b;
    if (sel < 0)
        sel = 0;
    else if (sel > 5)
        return;
    for (i = 0; i < n; i++) {
        sub_08019D0C(i, sel, n, gUnk_0300007C[i].x1, gUnk_0300007C[i].x0);
        if (gUnk_0300007C[i].x0 != 0) {
            sub_080185EC(&gUnk_0807921C[i], sel + 1);
            sub_080186B0(&gUnk_08078F4C[i], i + sel * 7);
        } else {
            sub_080185EC(&gUnk_0807921C[i], 0);
            sub_080187C0(&gUnk_08078F4C[i], i + sel * 7, 0xE);
        }
    }
    sub_08019D0C(i, sel, n, gUnk_0300007C[i].x1, gUnk_0300007C[i].x0);
    if (gUnk_0300007C[i].x0 != 0) {
        if (gUnk_03000082 == 2) {
            if (i <= 5)
                sub_08018528(&gUnk_080790B4[i], sel + 1);
            else
                sub_08018418(&gUnk_080790B4[i], sel + 1);
            sub_080186B0(&gUnk_08078F4C[i], i + sel * 7);
        } else {
            if (i <= 5)
                sub_080185EC(&gUnk_0807921C[i], sel + 1);
            else
                sub_08018418(&gUnk_0807921C[i], sel + 1);
            sub_080186B0(&gUnk_08078F4C[i], i + sel * 7);
        }
    } else {
        if (n == i && gUnk_03000082 == 2) {
            if (i <= 5)
                sub_080185EC(&gUnk_0807921C[i], sel + 1);
            else
                sub_08018418(&gUnk_0807921C[i], sel + 1);
        } else {
            if (i <= 5)
                sub_080185EC(&gUnk_0807921C[i], 0);
            else
                sub_08018418(&gUnk_0807921C[i], 0);
        }
        sub_080187C0(&gUnk_08078F4C[i], i + sel * 7, 0xE);
    }
    i++;
    for (; i <= 6; i++) {
        sub_08019D0C(i, sel, n, gUnk_0300007C[i].x1, gUnk_0300007C[i].x0);
        if (gUnk_0300007C[i].x1 != 0) {
            if (i <= 5)
                sub_080185EC(&gUnk_0807921C[i], sel + 1);
            else
                sub_08018418(&gUnk_0807921C[i], sel + 1);
            sub_080186B0(&gUnk_08078F4C[i], i + sel * 7);
        } else if (gUnk_0300007C[i].x0 != 0) {
            if (i <= 5)
                sub_080185EC(&gUnk_0807921C[i], sel + 1);
            else
                sub_08018418(&gUnk_0807921C[i], sel + 1);
            sub_080186B0(&gUnk_08078F4C[i], i + sel * 7);
        } else if (i <= 5) {
            sub_080185EC(&gUnk_0807921C[i], 0);
            sub_080187C0(&gUnk_08078F4C[i], i + sel * 7, 0xE);
        } else {
            sub_08018418(&gUnk_0807921C[i], sel + 1);
            sub_080186B0(&gUnk_08078F4C[i], i + sel * 7);
        }
    }
}
