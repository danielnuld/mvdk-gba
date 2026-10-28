/* NONMATCHING: p reloads now written as direct gUnk_030001C4 accesses (first block matches); remaining (~240 lines) is register allocation in the case 1 key handlers (&p->xB4 in r1 instead of r2, the zero reused from keys & 0x40) and the later cases
 * Round 10: normalised diff (registers/stack masked) is only ~44 lines; tried a u16 keys local, --/-= forms and a
 * s32 *q = &p->xB4 in case 1: no change (keys local worse). Case 0/2: the ROM keeps row (sel & ~3) in r7 and sets a
 * zero (r5) before the k = row - 1 loop, reused as PLAY's 0 args.
 * Round 11 (244 -> 82): case 1's `i` is a block-scoped local (the function-scope one shared the first loop's
 * registers); do { } while (0) on `sel = p->xC0`, `row = sel & ~3`, the first `PLAY(0xB2)` of the 0x80 arm and
 * `gUnk_03001730[0] = ...` (greedy hill-climb, levels 1-3, nothing more found). Left: case 1 &p->xB4 in r1 vs r2,
 * case 0/2 the zero (r5) set before the k loops for PLAY's args, and the `done:` tail (v & 3 computed late, pool order).
 Round 12 (82 -> 34): done tail rewritten (row = v >> 2; col = v & 3 reuse the case variables -> r7; the tail reads
 * gUnk_030001C4 directly and uses a block-scoped q, fixing the pool order); the zero for PLAY(0xB2) after the k loops
 * comes from an explicit z = 0 in the for-init passed as the 0 args (gives movs r5,#0 before the loop).
 * Left: case 1 &p->xB4 in r1 (ROM r2/r3, value r1) and the tail's table read: ROM ldr r2,=tbl; adds r2,#1;
 * adds r0,r0,r2 vs ours idx+1 (tried (tbl+1)[i], t++ local, u8[][2] / struct {a,b} casts, u16 >> 8, split
 * index locals: all fold the +1/+4 into the ldrb offset or the pool symbol). Case 1 xB4: q pointer, v local,
 * reordered compares: no gain.
 */
#include "global.h"
extern u16 gKeysPressed;

struct E {
    u8 pad[0x14];
};

struct P {
    struct E e[9];
    s32 xB4;
    s32 xB8;
    s32 xBC;
    s32 xC0;
    s32 xC4;
    u16 xC8;
    u16 xCA;
    s32 xCC;
    s32 xD0;
    u8 xD4[0xE];
    u8 xE2[4];
};

struct Ent {
    u8 pad[8];
    u8 x08;
};

struct H {
    struct Ent *p[12];
    s16 x30;
    u16 x32;
};

extern struct P *gUnk_030001C4;
extern struct H *gUnk_0807CA98;
extern u8 gUnk_0807CA2C[];
extern void *gUnk_0807CA94;
extern u16 gUnk_03001730[];
extern u16 gUnk_03001708;
extern u8 gUnk_03000BBC;
extern u8 gUnk_03000B74;
extern u8 gUnk_03000BB4;
extern u8 gUnk_03000B80;
extern const u8 gUnk_08076800[];

void sub_080331FC(void);
s32 sub_08029C20(void);
void sub_080280CC(struct E *e, s32 a);
void sub_0802ED28(s32 i);
void sub_0802ED74(s32 i);
s32 sub_0802F108(s32 i);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080070E8(u32 a, u32 b);
void sub_0802EEC8(s32 i);
void sub_0802EE54(void);
void sub_0802A370(u32 a, void *b, u32 c);
void sub_0802ECC8(void);
void sub_0801B310(void);
void CpuSet(const void *src, void *dst, u32 control);

#define PLAY(n) sub_08071990(n, 8, 0x10, 0x40, 0, 0x80, 0)
#define REG_DISPCNT (*(volatile u16 *)0x04000000)

void sub_0802DF50(void)
{
    s32 i;
    struct P *p;

    sub_080331FC();
    sub_08029C20();
    for (i = 0; i < 9; i++)
        sub_080280CC(&gUnk_030001C4->e[i], -1);

    p = gUnk_030001C4;
    if (p->xBC != p->xC4) {
        if (p->xBC == 6) {
            sub_0802ED28(8);
        } else if (p->xBC == 3) {
            REG_DISPCNT &= 0xFEFF;
            p->xD0 = 0;
            sub_0802ED28(7);
        }
        if (gUnk_030001C4->xC4 == 2) {
            REG_DISPCNT |= 0x100;
            *(volatile u16 *)0x04000050 = 0x2A41;
            *(volatile u16 *)0x04000052 = 0xA0A;
            gUnk_03001730[0] = 0;
            gUnk_03001730[1] = 0;
            gUnk_030001C4->xD0 = 1;
        } else if (gUnk_030001C4->xC4 == 6) {
            sub_0802ED74(8);
        } else if (gUnk_030001C4->xC4 == 3) {
            sub_0802ED74(7);
        } else if (gUnk_030001C4->xC4 == 1) {
            gUnk_030001C4->xC0 = -1;
        }
        gUnk_030001C4->xBC = gUnk_030001C4->xC4;
    }

    switch (gUnk_030001C4->xBC) {
    case 1:
        p = gUnk_030001C4;
        p->xCA = gUnk_0807CA2C[1];
        if (gUnk_03001708 & 0x40) {
            if (p->xB4 > 0) {
                p->xB4--;
                PLAY(0xB2);
            }
        } else if (gUnk_03001708 & 0x80) {
            if (p->xB4 < p->xB8 - 1) {
                p->xB4++;
                PLAY(0xB2);
            }
        } else if (gUnk_03001708 & 0x10) {
            if (gUnk_0807CA98->x30 > 0) {
                s32 j, k;

                for (j = 0, k = p->xB4 * 4; j <= 11; j++, k++) {
                    if (k > 11)
                        k = 0;
                    if (sub_0802F108(k)) {
                        gUnk_030001C4->xC0 = k;
                        break;
                    }
                }
                PLAY(0x17);
                gUnk_030001C4->xC4 = 0;
            }
        }
        if (gKeysPressed & 9) {
            switch (gUnk_030001C4->xB4) {
            case 0:
                PLAY(0x23);
                if (gUnk_0807CA98->x30 <= 11)
                    sub_080070E8(0x1A, 0);
                else
                    gUnk_030001C4->xC4 = 6;
                break;
            case 1:
                if (gUnk_0807CA98->x30 > 0) {
                    s32 i;

                    PLAY(0x23);

                    gUnk_030001C4->xC4 = 2;
                    i = 0;
                    if (gUnk_0807CA98->p[0] == 0) {
                        do
                            i++;
                        while (i <= 10 && gUnk_0807CA98->p[i] == 0);
                    }
                    gUnk_030001C4->xC0 = i;
                } else {
                    PLAY(0x1B);
                }
                break;
            case 2:
                gUnk_03000BBC = 5;
                PLAY(0x23);
                gUnk_03000B74 = 0;
                sub_080070E8(0xC, 1);
                gUnk_030001C4->xCC = 1;
                break;
            }
        } else if (gKeysPressed & 2) {
            gUnk_03000BB4 = 0;
            sub_080070E8(3, 1);
            PLAY(0x16);
        }
        break;
    case 3:
        if (gKeysPressed & 0x20) {
            if (gUnk_030001C4->xB4 == 1) {
                gUnk_030001C4->xB4 = 0;
                PLAY(0x17);
            }
        } else if (gKeysPressed & 0x10) {
            if (gUnk_030001C4->xB4 == 0) {
                gUnk_030001C4->xB4 = 1;
                PLAY(0x17);
            }
        } else if (gKeysPressed & 0xB) {
            if (gUnk_030001C4->xB4 == 1 && !(gKeysPressed & 2)) {
                PLAY(0x23);
                gUnk_030001C4->xC4 = 4;
            } else {
                PLAY(0x16);
                gUnk_030001C4->xC4 = 1;
            }
            gUnk_030001C4->xB4 = 1;
        }
        break;
    case 0:
    case 2: {
        s32 sel, row, col, k, end;

        p = gUnk_030001C4;
        do { sel = p->xC0; } while (0);
        do { row = sel & ~3; } while (0);
        col = sel & 3;
        if (gUnk_03001708 & 0x40) {
            k = sel - 4;
            if (k >= 0 && sub_0802F108(k)) {
                gUnk_030001C4->xC0 = k;
                PLAY(0xB2);
                break;
            }
            { s32 z;
            for (k = row - 1, z = 0; k >= 0 && !sub_0802F108(k); k--)
                ;
            if (k >= 0) {
                gUnk_030001C4->xC0 = k;
                sub_08071990(0xB2, 8, 0x10, 0x40, z, 0x80, z);
            } else {
                PLAY(0x1B);
            } }
        } else if (gUnk_03001708 & 0x80) {
            k = sel + 4;
            if (k <= 11 && sub_0802F108(k)) {
                gUnk_030001C4->xC0 = k;
                do { PLAY(0xB2); } while (0);
                break;
            }
            { s32 z;
            for (k = row + 4, z = 0; k <= 11 && !sub_0802F108(k); k++)
                ;
            if (k <= 11) {
                gUnk_030001C4->xC0 = k;
                sub_08071990(0xB2, 8, 0x10, 0x40, z, 0x80, z);
            } else {
                PLAY(0x1B);
            } }
        } else if (gUnk_03001708 & 0x10) {
            if (col <= 2) {
                end = row + 4;
                for (k = sel + 1; !sub_0802F108(k) && k < end; k++)
                    ;
                if (k < end) {
                    gUnk_030001C4->xC0 = k;
                    PLAY(0x17);
                } else {
                    PLAY(0x1B);
                }
            } else {
                PLAY(0x1B);
            }
        } else if (gUnk_03001708 & 0x20) {
            end = row;
            for (k = sel - 1; !sub_0802F108(k) && k >= end; k--)
                ;
            if (k >= end) {
                gUnk_030001C4->xC0 = k;
                PLAY(0x17);
            } else if (gUnk_030001C4->xBC != 2) {
                struct P *q = gUnk_030001C4;
                s32 t = q->xC0 >> 2;

                q->xC4 = 1;
                q->xB4 = t;
                if (t >= q->xB8)
                    q->xB4 = q->xB8 - 1;
                PLAY(0x17);
            } else {
                PLAY(0x1B);
            }
        } else if (gKeysPressed & 9) {
            if (p->xBC == 2) {
                s32 n;
                u8 *s;

                p->xB4 = 0;
                p->xC4 = 3;
                n = p->xC0 + 1;
                CpuSet(gUnk_08076800, p->xD4, 7);
                s = gUnk_030001C4->xE2;
                if (n > 9)
                    *s++ = n / 10 + '0';
                *s++ = n % 10 + '0';
                s[0] = '?';
                s[1] = 0;
            } else {
                gUnk_03000B74 = sel;
                gUnk_03000BB4 = 1;
                gUnk_03000B80 = 0;
                gUnk_03000BBC = 5;
                sub_080070E8(0xC, 1);
            }
            PLAY(0x23);
        } else if (gKeysPressed & 2) {
            if (p->xBC == 2) {
                REG_DISPCNT &= 0xFEFF;
                p->xD0 = 0;
                p->xB4 = 1;
            } else {
                p->xB4 = sel >> 2;
                if (p->xB4 >= p->xB8)
                    p->xB4 = p->xB8 - 1;
            }
            gUnk_030001C4->xC4 = 1;
            PLAY(0x16);
        }
    done:
        if (gUnk_030001C4->xBC == 2) {
            s32 v = gUnk_030001C4->xC0;

            row = v >> 2;
            col = v & 3;
            gUnk_03001730[1] = -row * 40;
            gUnk_03001730[0] = -col * 40;
        }
        { struct P *q = gUnk_030001C4;
        q->xCA = gUnk_0807CA2C[(gUnk_0807CA98->p[q->xC0]->x08 + 2) * 2 + 1]; }
        break;
    }
    case 4:
        sub_0802EEC8(gUnk_030001C4->xC0);
        sub_0802EE54();
        gUnk_030001C4->xC4 = 5;
        break;
    case 5:
        sub_0802A370(2, gUnk_0807CA94, 0x68);
        gUnk_030001C4->xC4 = 1;
        break;
    case 6:
        if (gKeysPressed & 0xB) {
            if (gKeysPressed & 2)
                PLAY(0x16);
            else
                PLAY(0x23);
            gUnk_030001C4->xC4 = 1;
        }
        break;
    }
    sub_0802ECC8();
    sub_0801B310();
}
