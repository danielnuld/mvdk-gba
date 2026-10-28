/* NONMATCHING: 178 -> 160 (round 10). The first switch is a goto chain (`if (xBC == 0) goto a0; if (xBC == 2) goto c;
   if (xBC != 3) goto d; goto c;`): gives the ROM's linear cmp #0/#2/#3 tests (a switch makes a range test or a tree,
   a split `case 2: ... case 3: ...` a balanced tree, `||` a subs/cmp range); the function-scope a holds the case-0 x
   and the default case's 1 flag (ROM movs r6,#1, no CSE with the xBC == 1 test).
   Left: &gUnk_030001C4 at the start should be a gcse temp in r8 (ours r6); case 0's a is r6 (ROM a block temp in r1)
   but a block-scoped a0 with a = 1 only in default is worse (174); b computed straight into r7 (ROM temp, then a dead
   `adds r7, r2, #0` copy: in the ROM a/b stay live through the colour loop, so its 0xFFF mask is in sb and i in ip);
   colour-loop next row pointer (ROM r5 + mov sl at the bottom: `ptr += 0x20` after the m loop gives that, 162).
   Round 12 (160 -> 148): `ptr += 0x20` after the m loop plus an empty `asm("" :: "r"(a), "r"(b))` at the end of the
   colour-loop body (a/b live through it: the 0xFFF mask goes to sb, next-row pointer r2 + mov sl at the bottom), and
   `a *= 8; b *= 8; a += 3; b += 0x11;` (ROM's lsls/lsls/adds/adds order). Without the asm: 158-160.
   Analysis: the ROM's `adds r7, r2, #0` is b = y with the arg computed from y: b stays a separate long-lived pseudo
   (r7) and post-reload CSE rewrote b*8 to y*8. A block temp y with `b = y;` (and/or a0 temp for case 0's x): 186 (the
   b set becomes dead and is deleted, a moves to r8). asm uses of a/b at entry or after the 9-iteration loop to keep
   r6/r7 busy (sym address to r8): 148-208, the sym address stays in r6. Colour loop counter as k / a new var, j for the
   9-iteration loop: 200-220.
   Round 13: asm uses of a/b at entry (no effect: they are set before any use), case 0 with a block temp x (and y,
   `b = y`), case 1 with `b = y`: 148-186. In the ROM b's copy survives though b is dead (the colour loop resets
   it), so the b * 8 arg was probably rewritten after flow (reload_cse); no C form found.
 * Round 14: not worked on beyond a priority dump (time spent on the other drafts); ideas from round 14 elsewhere:
 * empty asm("") fillers lower a pseudo's priority via live_length; a dummy `asm("" : "=l"(dm))` ... `asm("" :: "l"(dm))`
 * reserves a low register over a range (ROM registers busy with no visible use).
 * Round 15: not worked (time).
 * Round 16 (148 -> 116, normalised 38 -> 28): two dummy "=l" reservations (d0/d1, 2 do-while(0) levels) from entry
 * to after the first if-chain and two more (e0/e1, 1 level) around the 9-iteration loop keep r6/r7 busy so the
 * gUnk_030001C4 address goes to r8 as in the ROM (one dummy is not enough; "r" dummies go to r8/r9); the loop reads
 * through a block-scoped `struct P **pt = &gUnk_030001C4` (address load before the movs r5/r4 inits) and the switch
 * uses its own `p2` (ROM: address r4, p a temp in r1). Left: after the loop address r4 / p r5 swapped (ROM r5/r4),
 * case 0/1 b computed straight into r7 (ROM in r2, then the dead `adds r7, r2, #0` copy), case 1's p temp r3 (ROM r1),
 * colour-loop registers. Tried for the b copy: `b = t_ = expr` + asm use of b after the call, asm-tied copies
 * (`asm("" : "=r"(t2) : "0"(t_))`, b = t_ before or b = t2 after it), volatile tie for b: CSE/local-alloc always
 * computes into b (116-156); a block temp a0 for case 0's x (156); greedy do-while levels (no gain).
 * Round 17 (116 -> 70, normalised 28 -> 14): colour loop rewritten with fresh counters n (outer) and t (inner; the
 * ROM has them in r0/ip and r4: the 9-loop i and the first m loop share no register with them) and `col <<= 12`
 * before the loop (ROM shifts at the join, lsls r2 before movs r0, #0); the mask then goes to sb only if a/b are
 * allocated before n+1 (n+1 is LO_REGS-preferring; it reaches ip through the alternate class only when r6/r7 are
 * already taken): 2 asm uses each of a and b at the end of the colour-loop body (1+1: 144, 1+3/2+3: 96); an asm use
 * of m in the m loop gives m r5 before a/b (2 uses: m takes r4 before k*0x14). Left: colour-loop statement order
 * (ROM: n+1, nextptr, t = 3; ours t = 3, nextptr, n+1; `n++, ptr += 0x20` in the for header gives the ROM order but
 * swaps n+1/nextptr (r5/ip: equal priorities .571, tie by allocno) and the latch copies), the pre-switch address
 * r5 / p r4 swap and the case 0/1 b copies (unchanged from round 16). Inner-loop forms tried: *ptr++ with
 * ptr += 0x1C, ptr[t] index, do-while outer, q in the for-init: all worse (74-148).
 */
#include "global.h"

struct E {
    u8 pad[0x14];
};

struct B {
    u8 pad_00[0xC];
    u8 *xC;
};

struct P {
    struct B *x00;
    u8 pad_04[6];
    s16 x0A;
    u8 x0C;
    u8 pad_0D[7];
    struct B *x14;
    u8 pad_18[6];
    s16 x1E;
    u8 pad_20[0xB4 - 0x20];
    s32 xB4;
    s32 xB8;
    s32 xBC;
    s32 xC0;
    u8 pad_C4[6];
    u8 xCA;
    u8 pad_CB[5];
    s32 xD0;
    u8 xD4[1];
};

struct Q {
    u8 pad_00[0x1C];
    u32 x1C[12];
};

struct R {
    u8 pad_00[8];
    u8 x08;
};

struct X {
    u8 pad_00[0x44];
    u32 x44;
};

extern struct P *gUnk_030001C4;
extern struct X gUnk_087DED6C;
extern u32 gUnk_0807CA88[];
extern s16 gUnk_0807CA90[];
extern u8 gUnk_0807684C[];
extern u8 gUnk_0807689C[];
extern u8 gUnk_0807CA2C[];
extern struct Q *gUnk_0807CA94;
extern struct R **gUnk_0807CA98;
extern u16 gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

s32 sub_08029C20(void);
void sub_0801B2CC(u32);
void sub_080351E0(void);
void sub_08028128(void *);
void sub_080281C8(void *, s32, s32, u16 *, u32);
void sub_0802E780(s32, s32);
void sub_08034CCC(void *, u32, u32, s32, u32);
void sub_08035108(u16 *);
s32 sub_0802F108(s32);
void sub_0801B4BC(void);

void sub_0802E888(void)
{
    volatile u32 v;
    u16 w;
    u32 tiles;
    u32 arg;
    struct P *p;
    struct P *p2;
    s32 i, o, j, k, m;
    s32 a, b;
    u16 *ptr;
    u32 d0, d1, e0, e1;
    s32 n, t;

    do { do { asm("" : "=l"(d0), "=l"(d1)); } while (0); } while (0);
    w = 0;
    v = 0xA0;
    DMA3_SET(&v, gUnk_03000EA0, 0x85000100);
    p = gUnk_030001C4;
    p->x0C = p->xCA + 1;
    if (sub_08029C20() == 0) {
        u32 st = gUnk_030001C4->xBC;
        if (st <= 1) {
            sub_0801B2CC(*(u32 *)(p->x00->xC + p->x0A * 0x24 + 8));
        } else if (st != 2) {
            if (st == 3) {
                sub_0801B2CC(*(u32 *)(gUnk_030001C4->x14->xC + gUnk_030001C4->x1E * 0x24 + 8));
            } else if (st == 6) {
                sub_0801B2CC(*(u32 *)(gUnk_030001C4->x14->xC + gUnk_030001C4->x1E * 0x24 + 8));
            }
        }
    }
    do { do { asm("" :: "l"(d0), "l"(d1)); } while (0); } while (0);
    tiles = gUnk_087DED6C.x44;
    do { asm("" : "=l"(e0), "=l"(e1)); } while (0);
    sub_080351E0();
    {
        struct P **pt = &gUnk_030001C4;
        for (o = 0, i = 8; i >= 0; o += 0x14, i--)
            sub_08028128((u8 *)*pt + o);
    }
    do { asm("" :: "l"(e0), "l"(e1)); } while (0);
    p = gUnk_030001C4;
    if (p->xBC == 0)
        goto a0;
    if (p->xBC == 2)
        goto c;
    if (p->xBC != 3)
        goto d;
    goto c;
  a0:
        {
            a = (p->xC0 & 3) * 5 + 8;
            b = (p->xC0 >> 2) * 5 + 1;
            sub_080281C8(p, a * 8, b * 8, &w, 1);
        }
  c:
        sub_0802E780(gUnk_030001C4->xC0, 0);
    goto e;
  d:
        sub_0802E780(0, 1);
        if (gUnk_030001C4->xBC == 1) {
            a = 1;
            b = gUnk_030001C4->xB4 * 5 + 4;
            sub_080281C8(gUnk_030001C4, 8, b * 8, &w, a);
            sub_08034CCC((void *)gUnk_0807CA88[gUnk_030001C4->xB4], 0xFFFF8001, 0x8D, -1, 3);
        }
  e:
    p2 = gUnk_030001C4;
    switch (p2->xBC) {
    case 3:
        sub_080281C8((u8 *)p2 + 0x14, gUnk_0807CA90[p2->xB4], 0x50, &w, 1);
        sub_08034CCC(gUnk_030001C4->xD4, 0xFFFF8001, 0x3A, -1, 0x12);
        break;
    case 4:
    case 5:
        break;
    case 6:
        sub_080281C8((u8 *)p2 + 0x14, 0x5C, 0x60, &w, 1);
        sub_08034CCC(gUnk_0807684C, 0xFFFF8001, 0x20, -1, 0x12);
        sub_08034CCC(gUnk_0807689C, 0xFFFF8001, 0x6D, -1, 2);
        break;
    }
    sub_08035108(&w);
    for (j = 0; j <= 11; j++) {
        u32 col;

        a = (j & 3) * 5 + 9;
        b = (j >> 2) * 5 + 2;
        ptr = (u16 *)(tiles + (b * 0x20 + a) * 2);
        if (sub_0802F108(j) == 0) {
            col = gUnk_0807CA2C[2];
        } else {
            arg = gUnk_030001C4->xD0;
            if (j == gUnk_030001C4->xC0) {
                arg = 0;
            } else if (gUnk_030001C4->xBC == 3) {
                continue;
            }
            k = 3;
            a *= 8;
            b *= 8;
            a += 3;
            b += 0x11;
            if ((gUnk_0807CA94->x1C[j] & 7) == 7 && j == gUnk_030001C4->xC0)
                k = 6;
            for (m = 0; m <= 2; m++, k++, a += 9) {
                if (gUnk_0807CA94->x1C[j] & (1 << m))
                    sub_080281C8((u8 *)gUnk_030001C4 + k * 0x14, a, b, &w, arg);
                asm("" :: "r"(m));
            }
            col = gUnk_0807CA2C[(gUnk_0807CA98[j]->x08 + 2) * 2];
        }
        col <<= 12;
        for (n = 0; n <= 3; n++) {
            u16 *q = ptr;
            for (t = 3; t >= 0; t--, q++)
                *q = (*q & 0xFFF) | col;
            ptr += 0x20;
            asm("" :: "r"(a)); asm("" :: "r"(a)); asm("" :: "r"(b)); asm("" :: "r"(b));
        }
    }
    sub_0801B4BC();
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x84000100);
    DMA3_SET((u8 *)gUnk_030001C4 + 0xF4, *(u32 *)((u8 *)gUnk_030001C4 + 0x8F4), 0x80000400);
}
