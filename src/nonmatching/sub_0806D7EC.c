/* NONMATCHING: logic complete (stage wave table: pick the active wave, step the animation trail, run the 30-opcode script at the frame counter gUnk_03001D70.x90); only register allocation differs: the ROM hoists tbl/&B74/&B58 into r8/sb/sl and keeps S in ip, and reloads the s8 row index in the first loop test, which our CSE merges (~820 diff lines, mostly shifted registers). */
#include "player.h"

struct Ctx {
    u16 arr[0x15];
    u16 x2A;
    u32 x2C;
    u32 a[15];
    u32 x6C;
    u32 x70;
    u32 x74;
    u32 x78;
    u32 x7C;
    u32 x80;
    u16 x84;
    u16 x86;
    u16 x88;
    u16 x8A;
    u16 x8C;
    u16 x8E;
    u32 x90;
    u16 x94;
    u16 x96;
    u16 x98;
    u8 pad_9A[2];
    u16 x9C;
    u16 x9E;
    u8 xA0;
};

struct Wv {
    u8 x00;
    u8 pad01[7];
    u32 x08;
    u32 x0C;
    u32 x10;
};

struct Ev {
    u32 x00;
    u32 x04;
};

struct Row {
    u8 x00;
    u8 pad01[3];
    void *x04;
};

extern u8 gUnk_030006E8;
extern s8 gUnk_03000B74;
extern s8 gUnk_03000B58;
extern struct Ctx gUnk_03001D70;
extern u32 gUnk_03001E20[6];
extern u32 gUnk_03001938;
extern struct Player *gUnk_030019AC;
extern struct Row gUnk_08B2D574[];
extern struct Row gUnk_08B2DC74[];

void sub_08071CD4(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

#define S gUnk_03001D70
#define ST gUnk_03001E20
static inline int ri(void) { return ((gUnk_03000B74 + 1) >> 1) + gUnk_03000B58 * 7; }
#define ROW(t) (t)[ri()]
#define WV(i) (((struct Wv *)ROW(gUnk_08B2D574).x04)[i])
#define SND() sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0)
#define CLR(i) if (ST[i] - 1 <= 1) ST[i] = 0

void sub_0806D7EC(void)
{
    u16 i;
    u8 found;

    if (gUnk_030006E8 != 0) {
        sub_08071CD4();
        gUnk_030006E8 = 0;
    }
    S.x84 = 0;
    found = 0;
    for (i = 0; i < ROW(gUnk_08B2D574).x00; i++) {
        if (WV(i).x0C <= S.x90 && ((WV(i).x08 & 4) != 0 || WV(i).x10 > S.x90)) {
            S.x8E = i;
            found = 1;
        }
    }
    if (found) {
        for (i = 0; i < WV(S.x8E).x00; i++)
            S.x84 += 0x10;
        if (S.x84 != 0) {
            if (WV(S.x8E).x08 & 1) {
                if (WV(S.x8E).x0C == S.x90)
                    S.x94 |= 1;
                else if (WV(S.x8E).x0C + 5 == S.x90)
                    S.x94 |= 2;
                else if (WV(S.x8E).x0C + 10 == S.x90)
                    S.x94 |= 4;
                else if (WV(S.x8E).x0C + 15 == S.x90)
                    S.x94 = (S.x94 & 0xFFFB) | 8;
                else if (WV(S.x8E).x0C + 20 == S.x90)
                    S.x94 = (S.x94 & 0xFFF7) | 0x10;
            } else {
                S.x94 = 0x13;
            }
            if ((WV(S.x8E).x08 & 6) == 2) {
                if (WV(S.x8E).x10 == S.x90)
                    S.x94 &= 0xFFFE;
                else if (WV(S.x8E).x10 - 5 == S.x90)
                    S.x94 &= 0xFFFD;
                else if (WV(S.x8E).x10 - 10 == S.x90)
                    S.x94 &= 0xFFFB;
                else if (WV(S.x8E).x10 - 15 == S.x90)
                    S.x94 = (S.x94 | 4) & 0xFFF7;
                else if (WV(S.x8E).x10 - 20 == S.x90)
                    S.x94 = (S.x94 | 8) & 0xFFEF;
            }
        }
    }
    S.arr[S.x2A] = (gUnk_030019AC->x >> 8) + 0x10;
    if (S.x90 > 5) {
        if (S.x2A > 4)
            S.x8A = S.arr[S.x2A - 5];
        else
            S.x8A = S.arr[S.x2A + 0x10];
    } else {
        S.x8A = (gUnk_030019AC->x >> 8) + 0x10;
    }
    if (S.x90 > 10) {
        if (S.x2A > 9)
            S.x8C = S.arr[S.x2A - 10];
        else
            S.x8C = S.arr[S.x2A + 11];
    } else {
        S.x8C = (gUnk_030019AC->x >> 8) + 0x10;
    }
    if (S.x90 > 0x14) {
        if (S.x2A > 0x13)
            S.x86 = S.arr[S.x2A - 0x14];
        else
            S.x86 = S.arr[S.x2A + 1];
    } else {
        S.x86 = (gUnk_030019AC->x >> 8) + 0x10;
    }
    S.x96 = (S.x8C > S.x8A ? S.x8C - S.x8A : S.x8A - S.x8C) >> 1;
    S.x98 = (S.x86 > S.x8C ? S.x86 - S.x8C : S.x8C - S.x86) >> 1;
    S.x2A++;
    if (S.x2A > 0x14)
        S.x2A = 0;
    S.x88 = (gUnk_030019AC->y >> 8) - 0x2E;
    for (i = 0; i < ROW(gUnk_08B2DC74).x00; i++) {
        struct Ev *e = &((struct Ev *)ROW(gUnk_08B2DC74).x04)[i];
        if (e->x04 != S.x90)
            continue;
        switch (e->x00) {
        case 0: ST[0] = 0; break;
        case 1: ST[1] = 0; break;
        case 2: ST[2] = 0; break;
        case 3: ST[3] = 0; break;
        case 4: ST[4] = 0; break;
        case 5: ST[5] = 0; break;
        case 6:
            ST[0] = 0; ST[1] = 0; ST[2] = 0; ST[3] = 0; ST[4] = 0; ST[5] = 0;
            break;
        case 7:
            SND(); ST[0] = 1; CLR(1); CLR(2); CLR(3);
            break;
        case 8:
            SND(); CLR(0); ST[1] = 1; CLR(2); CLR(3);
            break;
        case 9:
            SND(); CLR(0); CLR(1); ST[2] = 1; CLR(3);
            break;
        case 10:
            SND(); CLR(0); CLR(1); CLR(2); ST[3] = 1;
            break;
        case 11:
            SND(); ST[4] = 1;
            break;
        case 12:
            SND(); ST[5] = 1;
            break;
        case 13:
            S.x9E = 0; ST[0] = 2; CLR(1); CLR(2); CLR(3);
            break;
        case 14:
            S.x9E = 0; CLR(0); ST[1] = 2; CLR(2); CLR(3);
            break;
        case 15:
            S.x9E = 0; CLR(0); CLR(1); ST[2] = 2; CLR(3);
            break;
        case 16:
            S.x9E = 0; CLR(0); CLR(1); CLR(2); ST[3] = 2;
            break;
        case 17:
            S.x9E = 0; ST[4] = 2;
            break;
        case 18:
            S.x9E = 0; ST[5] = 2;
            break;
        case 19:
            S.x9E = 0; S.xA0 = 1;
            break;
        case 20:
            S.xA0 = 0;
            break;
        case 21: ST[0] = 3; break;
        case 22: ST[1] = 3; break;
        case 23: ST[2] = 3; break;
        case 24: ST[3] = 3; break;
        case 25: ST[4] = 3; break;
        case 26: ST[5] = 3; break;
        case 27:
            ST[0] = 3; ST[1] = 3; ST[2] = 3; ST[3] = 3; ST[4] = 3; ST[5] = 3;
            break;
        case 28:
            gUnk_03001938 |= 0x800;
            gUnk_030006E8 = 1;
            break;
        case 29:
            gUnk_03001938 &= 0xFFFFF7FF;
            break;
        }
    }
    S.x90++;
}
