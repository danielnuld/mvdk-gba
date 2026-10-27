/* NONMATCHING: transcribed from the ROM (all logic done); the table index is an s32 local (signed bgt like the ROM).
   428 diff lines (was 448). Round 10: in this function plain u16 field stores of 0xFFFF / 0 (x30, x32, x46) expand
   bitfield-style (ldrh; orr/and; strh, visible in -dr) where the ROM has ldr =0xFFFF; strh: `*(s16 *)&t->x30 = -1`
   gives the plain store (the same cast on x46/x32 makes the total worse). Loop: loop.c hoists both the 0x80 (6
   matching movables: the cmd/x16/x17/x10 & 0x80 tests and the x16 = 0x80 store) and the 0, neither gets a register,
   the preheader is empty and jump2 cross-jumps the first `cmd = *p++` test into the bottom copy; the ROM hoists only
   the 0 (into sl). s8 x16 = -0x80, s16 x46 = -1, do/for/goto loop forms do not change that.
   Left as before: register allocation (e, &e->tr[0], the mask and &t->x25 in stack slots) differs throughout */
#include "../sound/snd.h"

struct Vox {
    u8 pad00[0xC];
    u8 x0C;
    u8 x0D;
    u8 x0E;
    u8 pad0F;
    u8 x10;
    s8 x11;
    u8 pad12[0x16];
    u8 x28;
    u8 pad29[7];
};

struct Inst {
    u8 pad00[0x16];
    u8 x16;
    u8 x17;
    u8 pad18[3];
    u8 x1B[0x119];
    u16 x134;
    u8 pad136[2];
    struct Vox *x138;
};

struct Hdr {
    u8 pad00[0x144];
    s16 x144[1];
};

struct Trk {
    u16 x00;
    u8 x02;
    u8 pad03;
    u16 x04;
    u8 pad06[2];
    u16 x08;
    u8 x0A;
    u8 pad0B;
    u16 x0C;
    u8 pad0E[2];
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 x17;
    u8 x18;
    u8 x19;
    u8 x1A;
    u8 x1B;
    s8 x1C;
    u8 x1D;
    u16 x1E;
    u32 x20;
    u8 x24;
    u8 x25;
    u16 x26;
    u16 x28;
    u16 x2A;
    u8 x2C;
    u8 x2D;
    s8 x2E;
    s8 x2F;
    u16 x30;
    u16 x32;
    u8 x34[8];
    struct Inst *x3C;
    struct Vox *x40;
    u8 pad44[2];
    u16 x46;
    u8 pad48[4];
};

struct Eng {
    struct Hdr *hdr;
    struct Trk tr[16];
    u8 pad4C4[0x20];
    u8 *pos;
    u8 pad4E8[0x14];
    u32 mask;
};

extern u8 gUnk_08B39F1C[];
extern u8 gUnk_08EBFE90[];

u32 sub_080722A8(struct Eng *, struct Trk *);
void sub_080731C4(struct Eng *, struct Trk *);
void sub_08073464(struct Trk *);

void sub_08072368(struct Eng *e)
{
    struct Trk *tr = e->tr;
    u32 mask = 0;
    u8 *p = e->pos;
    u8 cmd = *p++;

    while (cmd != 0) {
        u32 i = (u8)((cmd & 0x3F) - 1);

        if (i < 16) {
            struct Trk *t;
            u8 *q;

            mask |= 1 << i;
            t = &tr[i];
            if (cmd & 0x80) {
                cmd = *p++;
            } else {
                cmd = t->x25;
            }
            q = &t->x25;
            {
                s32 k = gUnk_08B39F1C[t->x18];
                if (k < 8 && t->x1A != 0)
                    t->x34[k] = t->x1A;
            }
            t->x1A = 0;
            t->x18 = 0;
            t->x14 = 0;
            t->x12 = 0;
            t->x10 = 0;
            t->x16 = 0x80;
            if (cmd & 2) {
                t->x12 = *p;
                t->x13 = *p & 0xFF;
                p++;
                goto inst;
            } else if (cmd & 0x20) {
                t->x12 = t->x13;
inst:
                t->x3C = (struct Inst *)(gUnk_08EBFE90 + e->hdr->x144[t->x12 - 1] * 0x13C);
                if (t->x3C->x17 & 0x80)
                    t->x2D = t->x3C->x17 & 0x7F;
                if (t->x40 != 0) {
                    t->x2C = t->x40->x0C;
                    t->x24 = t->x40->x0C;
                    if (!(t->x40->x10 & 0x80))
                        t->x2D = t->x40->x10;
                }
            }
            if (cmd & 4) {
                t->x14 = *p;
                t->x15 = *p & 0xFF;
                t->x16 = p[1];
                t->x17 = p[1] & 0xFF;
                p += 2;
            } else if (cmd & 0x40) {
                t->x14 = t->x15;
                t->x16 = t->x17;
            }
            if (cmd & 8) {
                t->x18 = *p;
                t->x19 = *p & 0xFF;
                t->x1A = p[1];
                t->x1B = p[1] & 0xFF;
                p += 2;
                {
                    s32 k = gUnk_08B39F1C[t->x18];
                    if (k < 8 && t->x1A == 0)
                        t->x1A = t->x34[k];
                }
            } else if (cmd & 0x80) {
                t->x18 = t->x19;
                t->x1A = t->x1B;
            }
            if (cmd & 1) {
                t->x10 = *p;
                t->x11 = *p & 0xFF;
                p++;
                goto note;
            } else if (cmd & 0x10) {
                t->x10 = t->x11;
note:
                if (t->x10 <= 0x78) {
                    u16 n = t->x10;
                    u32 nn = t->x10;

                    if (t->x18 == 3 || t->x18 == 5) {
                        t->x2A = 0x1E40 - ((t->x40->x11 + (s16)n - 12) << 16 >> 10) - (t->x1C << 24 >> 25);
                    } else {
                        struct Inst *ins = t->x3C;

                        if (ins != 0) {
                            struct Vox *v = (struct Vox *)((u8 *)ins->x138 + ins->x1B[(s16)n] * 0x30);

                            if (ins->x17 & 0x80)
                                t->x2D = ins->x17 & 0x7F;
                            if (v->x28 < 3)
                                t->x46 = 0;
                            else
                                t->x46 = 0xFFFF;
                            t->x20 = 0;
                            t->x1E = 1;
                            t->x40 = v;
                            if (!(v->x10 & 0x80))
                                t->x2D = v->x10;
                            t->x2C = v->x0C;
                            t->x1C = v->x0E;
                            t->x2F = (t->x2E * ins->x16) >> 6;
                            t->x2F = (t->x2F * v->x0D) >> 6;
                            t->x00 = 0x4000;
                            t->x04 = 0;
                            t->x02 = 0;
                            t->x08 = 0x2000;
                            t->x0C = 0;
                            t->x0A = 0;
                            nn = ((s16)n + t->x40->x11) & 0xFFFF;
                        }
                        *(s16 *)&t->x30 = -1;
                        t->x32 = 0;
                        t->x26 = t->x28 = 0x1E40 - (((s32)((nn << 16) + 0xFFF40000)) >> 10) - t->x1C / 2;
                        t->x24 = t->x2C;
                        if (t->x1D & 1) {
                            t->x1D = (t->x2C << 1) | 1;
                        } else {
                            t->x1D = t->x2C << 1;
                            sub_080722A8(e, t);
                        }
                    }
                } else if (t->x10 == 0x79) {
                    if (t->x3C != 0)
                        t->x32 = (t->x3C->x134 << 1) | 1;
                } else {
                    t->x2C = 0;
                }
                if (t->x18 == 4 || t->x18 == 6)
                    t->x46 = 0xFFFF;
            }
            if (!(t->x16 & 0x80))
                t->x2D = t->x16;
            sub_080731C4(e, t);
            sub_08073464(t);
            *q = cmd;
        }
        cmd = *p++;
    }
    e->mask = mask;
    e->pos = p;
}
