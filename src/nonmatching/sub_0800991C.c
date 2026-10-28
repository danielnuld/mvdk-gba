/* NONMATCHING: logic complete. The 0x20000 search is a plain for loop with break (loop.c then moves the found block before the loop, as in the ROM). Left: register allocation and loop-invariant hoisting in the four x63/x69-style tick loops (ROM keeps &gUnk_03000A10 in r6 and recomputes +0x69 / -6 inside the loops, ours hoists them into high registers), the store order *fr then *tm (ROM loads the 0 first), and the tail of the function
 * Round 16: structure already matches (same insn count; 340 pool/branch-normalised diff lines, 266 register-normalised):
 * what is left is register allocation per block. flags & 1 block: ROM f (gUnk_030008E4 byte) in ip and &gUnk_030008E4
 * in r7 (reusing the constant-1 register), ours f r4 / pointer r8; a block-scoped `u8 *pf` for all E4 accesses: 348.
 * Round 17 (748 -> 376): the four tick loops now have the ROM insns: per body `u8 *hs = (u8 *)&gUnk_03000A10; u8 *tm =
 * hs + 0x69 + i; u8 *fr = hs + 0x63 + i;` (tm first: cse rewrites hs + 0x63 as (hs + 0x69) - 6 through the related
 * value; the symbol in a register gives `adds r0, rB, #0; adds r0, #0x69` and the loop is > 26 insns so loop.c leaves
 * the life-1 adds inside). Field forms (&hs->x69[i], a function-wide hs, fr = tm - 6, fr first): 427-483. Left:
 * registers only (base r5 / i r7 vs ROM r6 / r5 in the loops; the flags & 1 block as in round 16; store order).
 * Round 18 (376 -> 348 raw, 134 -> 116 register-normalised): the shift counts `x61 >> gUnk_030019AC->x34` and
 * `1 << x34` lose their (u8) casts (the ROM does `movs #0; ldrsb` then asrs/lsls: a plain s8 load; the cast gave
 * ldrb); the tick loops store the 0 first (`{ u8 zero = 0; *fr = *fr + 1; *tm = zero; }`: the ROM's
 * `movs r1, #0; strb; strb`). Left: per-block registers (flags & 1 block, loop base/counter, hoisted constants).
 * Round 19 (348 -> 346 raw, normalised 116 -> 96): the entry test of the x84->x0C loop is `(s32)i < x34` like its
 * do-while test (ROM bge; the u32 i gave bhs). Left as before: per-block registers and hoisted constants (the x0C
 * block hoists &gUnk_03001BA0 into sl before the test, the x63/x69 bases come out ip/r8 swapped, &A10 + 0x69 + i
 * is formed as (i + 0x69) + base instead of i + (base + 0x69) in that loop).
 */
#include "global.h"

struct HS {
    u8 pad00[0xC];
    u8 xC;
    u8 xD;
    u8 xE;
    u8 xF;
    u8 x10;
    u8 pad11[0x1F];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 x33;
    u8 pad34[0x20];
    s32 x54;
    s32 x58;
    u8 pad5C[4];
    u8 x60;
    u8 x61;
    u8 x62;
    u8 x63[6];
    u8 x69[6];
    u8 x6F[6];
    u8 x75[6];
    u8 pad7B[3];
    u8 x7E;
    u8 x7F;
    s16 x80;
    u8 pad82[0x1A];
    u32 x9C[6];
    u16 xB4;
    u8 padB6;
    u8 xB7;
    u8 xB8;
    u8 xB9;
    u8 xBA;
    u8 xBB;
    u8 xBC;
    u8 xBD;
    u8 xBE;
    u8 padBF;
    u8 *xC0;
    u8 *xC4;
    u8 *xC8;
    u8 xCC;
    u8 padCD;
    u8 xCE;
    u8 xCF;
    s16 xD0;
    s16 xD2;
    u8 xD4;
    u8 xD5;
};

struct E {
    u8 a;
    u8 b;
    u8 pad[0x22];
};

struct In {
    u32 pad[3];
    u32 x0C;
};

struct Obj {
    u8 pad[0x34];
    s8 x34;
    u8 pad35[0x4F];
    struct In *x84;
};

extern struct HS gUnk_03000A10;
extern s32 gUnk_03000B4C;
extern s32 gUnk_03000B6C;
extern u8 gUnk_03000BBC;
extern s32 gUnk_03000B54;
extern s8 gUnk_03000B58;
extern s8 gUnk_03000B74;
extern s8 gUnk_03000B80;
extern u32 gUnk_03000B90[];
extern u32 gUnk_03001A1C;
extern u32 gUnk_030009C0;
extern u8 gUnk_03001BC8;
extern u8 gUnk_03001BA0;
extern u32 gUnk_03001B30[];
extern u8 gUnk_030008E4;
extern u8 gUnk_03001A30[];
extern u32 gUnk_03001938;
extern struct Obj *gUnk_030019AC;
extern struct Obj *gUnk_03001C78;
extern u8 gUnk_03000A71;
extern u8 gUnk_03000A72;
extern struct E gUnk_082E9574[];
extern struct E gUnk_082F1898[];
extern struct E gUnk_082F1680[];
extern struct E gUnk_082F1AB0[];
extern struct E gUnk_08587E38[];
extern u8 gUnk_082F1930[];
extern u8 gUnk_082F1718[];
extern u8 gUnk_082F1B48[];

void CpuSet(void *, void *, u32);
void sub_0802FB18(void *, s32);
s32 sub_0801095C(s32, s32, s32);
u32 sub_08066C70(s16 *, s16 *);
void sub_08009878(void);
void sub_08008DA0(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_0800991C(void)
{
    s32 a = gUnk_03000B4C + gUnk_03000B6C;
    u8 c = gUnk_03000BBC;
    s32 t = (gUnk_03000B54 * 0x444) >> 16;
    u16 z0, z1, z2;
    s32 v;
    s32 q;
    s32 cc;
    u32 flags;
    u32 i;

    if (gUnk_03000A10.x30 != 1) return;
    gUnk_03000A10.xCC = 0;
    z0 = 0;
    CpuSet(&z0, &gUnk_03000A10, 0x01000003);
    z1 = 0;
    CpuSet(&z1, (u8 *)&gUnk_03000A10 + 0xC, 0x01000001);
    z2 = 0;
    CpuSet(&z2, (u8 *)&gUnk_03000A10 + 0xE, 0x01000001);
    sub_0802FB18(&gUnk_03000A10, a);
    sub_0802FB18((u8 *)&gUnk_03000A10 + 6, sub_0801095C(gUnk_03000B58, gUnk_03000B74, gUnk_03000B80));

    q = (t * 41) >> 12;
    gUnk_03000A10.x10 = q;
    t = t - gUnk_03000A10.x10 * 100;
    if (t > 99) {
        t -= 100;
        gUnk_03000A10.xF++;
        if (gUnk_03000A10.xF > 5) {
            gUnk_03000A10.xF = 0;
            gUnk_03000A10.x10 = q + 1;
        }
    }
    gUnk_03000A10.xF = (t * 0x199A) >> 16;
    t = t - gUnk_03000A10.xF * 10;
    if (t > 9) {
        t -= 10;
        gUnk_03000A10.xF++;
        if (gUnk_03000A10.xF > 5) {
            gUnk_03000A10.xF = 0;
            gUnk_03000A10.x10++;
        }
    }
    gUnk_03000A10.xE = t;

    v = gUnk_03000B54;
    if (v <= 0x3B) {
        gUnk_03000A10.x33 = 6;
    } else if (v <= 0x167) {
        gUnk_03000A10.x32++;
        if (gUnk_03000A10.x32 <= 8)
            gUnk_03000A10.x33 = 4;
        else
            gUnk_03000A10.x33 = 5;
        if (gUnk_03000A10.x32 > 0xF) gUnk_03000A10.x32 = 5;
    } else if (v <= 0x383) {
        gUnk_03000A10.x32++;
        if (gUnk_03000A10.x32 <= 0x17)
            gUnk_03000A10.x33 = 3;
        else
            gUnk_03000A10.x33 = 0;
        if (gUnk_03000A10.x32 > 0x1E) gUnk_03000A10.x32 = 0;
    } else if (v <= 0x707) {
        gUnk_03000A10.x33 = 2;
    }

    cc = (s8)c;
    q = (cc * 0x199A) >> 16;
    gUnk_03000A10.xD = q;
    gUnk_03000A10.xC = cc - gUnk_03000A10.xD * 10;
    if (gUnk_03000A10.xC > 9) gUnk_03000A10.xC = 9;
    gUnk_03000A10.xD = q;

    if (gUnk_03000B80 == 4) {
        u32 r = sub_08066C70(&gUnk_03000A10.xD0, &gUnk_03000A10.xD2);
        gUnk_03000A10.xD4 = r;
        if ((u8)r != 0) {
            if (gUnk_03000A10.xCF >= gUnk_082E9574[gUnk_03000A10.xCE].b) {
                gUnk_03000A10.xCE++;
                gUnk_03000A10.xCF = 0;
                if (gUnk_03000A10.xCE > 5) gUnk_03000A10.xCE = 0;
            } else {
                gUnk_03000A10.xCF++;
            }
            gUnk_03000A10.xD5++;
            if (gUnk_03000A10.xD5 > 0x1F) gUnk_03000A10.xD5 = 0;
        } else {
            gUnk_03000A10.xCE = 0;
            gUnk_03000A10.xCF = 0;
            gUnk_03000A10.xD0 = 0;
            gUnk_03000A10.xD2 = 0;
            gUnk_03000A10.xD5 = 0;
        }
    }

    flags = gUnk_03000B90[8];
    if ((flags & 3) == 0) {
        if ((gUnk_03001A1C & 0x00901000) == 0 && gUnk_030009C0 == 0xD) sub_08009878();
    } else if (flags & 1) {
        if ((gUnk_03001BA0 | gUnk_03001BC8) == 0) gUnk_03001B30[5] |= 0x80;
        {
            u8 f = gUnk_030008E4;
            if (f & 1) {
                if (gUnk_03000A10.xB9 == gUnk_082F1898[gUnk_03000A10.xBC].b) {
                    gUnk_03000A10.xB9 = 0;
                    if (gUnk_03000A10.xBC <= 2)
                        gUnk_03000A10.xBC++;
                    else
                        gUnk_030008E4 = f & 0xFE;
                    gUnk_03000A10.xC0 = gUnk_082F1930 + gUnk_082F1898[gUnk_03000A10.xBC].a * 0x80;
                } else {
                    gUnk_03000A10.xB9++;
                }
            } else {
                gUnk_03000A10.xC0 = gUnk_082F1930;
            }
        }
        if (gUnk_030008E4 & 2) {
            if (gUnk_03000A10.xBA == gUnk_082F1680[gUnk_03000A10.xBD].b) {
                gUnk_03000A10.xBA = 0;
                if (gUnk_03000A10.xBD <= 2)
                    gUnk_03000A10.xBD++;
                else
                    gUnk_030008E4 &= 0xFD;
                gUnk_03000A10.xC4 = gUnk_082F1718 + gUnk_082F1680[gUnk_03000A10.xBD].a * 0x80;
            } else {
                gUnk_03000A10.xBA++;
            }
        } else {
            gUnk_03000A10.xC4 = gUnk_082F1718;
        }
        if (gUnk_030008E4 & 4) {
            if (gUnk_03000A10.xBB == gUnk_082F1AB0[gUnk_03000A10.xBE].b) {
                gUnk_03000A10.xBB = 0;
                if (gUnk_03000A10.xBE <= 2)
                    gUnk_03000A10.xBE++;
                else
                    gUnk_030008E4 &= 0xFB;
                gUnk_03000A10.xC8 = gUnk_082F1B48 + gUnk_082F1AB0[gUnk_03000A10.xBE].a * 0x80;
            } else {
                gUnk_03000A10.xBB++;
            }
        } else {
            gUnk_03000A10.xC8 = gUnk_082F1B48;
        }
        {
            u8 b8 = gUnk_03000A10.xB8;
            if (b8 <= 4 && gUnk_030008E4 == 0 && gUnk_03001A30[3] != 0 && gUnk_03001A30[4] != 0
                && gUnk_03001A30[5] != 0 && (gUnk_03001A1C & 0x00901000) == 0 && gUnk_030009C0 == 0xD) {
                gUnk_03000A10.xB7++;
                if (gUnk_03000A10.xB7 > 0xF) {
                    gUnk_03000A10.xB7 = 0;
                    gUnk_03000A10.xB8 = b8 + 1;
                }
            }
        }
        i = 0;
        do {
            if ((gUnk_03000A71 >> i) & 1) {
                u8 *hs = (u8 *)&gUnk_03000A10;
                u8 *tm = hs + 0x69 + i;
                u8 *fr = hs + 0x63 + i;
                if (*tm < gUnk_08587E38[*fr].b) {
                    *tm = *tm + 1;
                } else {
                    *fr = *fr + 1;
                    *tm = 0;
                    if (*fr > 0x1F) {
                        *fr = 0;
                        gUnk_03000A71 &= ~(1 << i);
                    }
                }
            }
            i = (u16)(i + 1);
        } while (i <= 5);
    } else if (flags & 2) {
        u8 *np;
        if (gUnk_03001938 & 0x20000) {
            for (i = 0; (s32)i < gUnk_030019AC->x34; i = (u16)(i + 1)) {
                if (gUnk_03000A10.xB4 == i * 30) {
                    gUnk_03000A10.x61 |= 1 << i;
                    gUnk_03000A10.x63[i] = 0;
                    gUnk_03000A10.x69[i] = 0;
                    sub_08071990(0x92, 8, 0x10, 0x40, 0, 0x80, 0);
                    break;
                }
            }
            i = 0;
            if (i < gUnk_03001BA0) {
                do {
                    if ((gUnk_03000A10.x61 >> i) & 1) {
                        u8 *hs = (u8 *)&gUnk_03000A10;
                        u8 *tm = hs + 0x69 + i;
                        u8 *fr = hs + 0x63 + i;
                        if (*tm < gUnk_08587E38[*fr].b) {
                            *tm = *tm + 1;
                        } else {
                            { u8 zero = 0; *fr = *fr + 1;
                            *tm = zero; }
                            if (*fr == 7) gUnk_03000A10.x9C[i] = 0;
                            if (*fr > 0x1F) {
                                *fr = 0;
                                gUnk_03000A10.x61 &= ~(1 << i);
                            }
                        }
                    }
                    i = (u16)(i + 1);
                } while (i < gUnk_03001BA0);
            }
            sub_08008DA0();
            gUnk_03000A10.xB4++;
        } else {
            if (gUnk_03001A1C & 0x10000000) {
                if (((gUnk_03000A10.x61 >> gUnk_030019AC->x34) & 1) == 0) {
                    gUnk_03000A10.x54 = 0x1E;
                    gUnk_03000A10.x61 |= 1 << gUnk_030019AC->x34;
                    gUnk_03000A10.x63[gUnk_030019AC->x34] = 0;
                    gUnk_03000A10.x69[gUnk_030019AC->x34] = 0;
                }
                if (gUnk_03000A10.x54 == 0) {
                    gUnk_03001A1C &= 0xEFFFFFFF;
                    np = &gUnk_03001BA0;
                } else {
                    gUnk_03000A10.x54--;
                    np = &gUnk_03001BA0;
                }
            } else {
                np = &gUnk_03001BA0;
                if (gUnk_030019AC->x84->x0C & 0x1000000) {
                    i = 0;
                    if ((s32)i < gUnk_030019AC->x34) {
                        do {
                            if (((gUnk_03000A10.x61 >> i) & 1) == 0) {
                                gUnk_03000A10.x61 |= 1 << i;
                                gUnk_03000A10.x63[i] = 0;
                                gUnk_03000A10.x69[i] = 0;
                            }
                            i = (u16)(i + 1);
                        } while ((s32)i < gUnk_030019AC->x34);
                    }
                    gUnk_030019AC->x34 = 0;
                }
            }
            i = 0;
            if (i < *np) {
                do {
                    if ((gUnk_03000A71 >> i) & 1) {
                        u8 *hs = (u8 *)&gUnk_03000A10;
                        u8 *tm = hs + 0x69 + i;
                        u8 *fr = hs + 0x63 + i;
                        if (*tm < gUnk_08587E38[*fr].b) {
                            *tm = *tm + 1;
                        } else {
                            { u8 zero = 0; *fr = *fr + 1;
                            *tm = zero; }
                            if (*fr > 0x1F) {
                                *fr = 0;
                                gUnk_03000A71 &= ~(1 << i);
                            }
                        }
                    }
                    i = (u16)(i + 1);
                } while (i < *np);
            }
            if (gUnk_03001A1C & 0x20000000) {
                if (((gUnk_03000A10.x62 >> gUnk_03001C78->x34) & 1) == 0) {
                    gUnk_03000A10.x58 = 0x1E;
                    gUnk_03000A10.x62 |= 1 << gUnk_03001C78->x34;
                    gUnk_03000A10.x6F[gUnk_03001C78->x34] = 0;
                    gUnk_03000A10.x75[gUnk_03001C78->x34] = 0;
                }
                if (gUnk_03000A10.x58 == 0)
                    gUnk_03001A1C &= 0xDFFFFFFF;
                else
                    gUnk_03000A10.x58--;
            }
            i = 0;
            do {
                if ((gUnk_03000A72 >> i) & 1) {
                    u8 *hs = (u8 *)&gUnk_03000A10;
                    u8 *tm = hs + 0x75 + i;
                    u8 *fr = hs + 0x6F + i;
                    if (*tm < gUnk_08587E38[*fr].b) {
                        *tm = *tm + 1;
                    } else {
                        *fr = *fr + 1;
                        *tm = 0;
                        if (*fr > 0x1F) {
                            *fr = 0;
                            gUnk_03000A72 &= ~(1 << i);
                        }
                    }
                }
                i = (u16)(i + 1);
            } while (i <= 3);
            {
                u8 r7e = gUnk_03000A10.x7E;
                if (r7e <= 0x19) {
                    if (gUnk_03000A10.x80 <= 0x77) {
                        gUnk_03000A10.x80++;
                    } else {
                        gUnk_03000A10.x7F++;
                        if (gUnk_03000A10.x7F > 3) {
                            gUnk_03000A10.x7E = r7e + 1;
                            gUnk_03000A10.x7F = 0;
                        }
                    }
                }
            }
        }
    }
}
