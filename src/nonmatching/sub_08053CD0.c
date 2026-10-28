/* NONMATCHING: 174 diff lines of ~1970, all registers except the loop. Logic complete (level-intro scene: ~24 layer
 * fills through sub_08055FB8, then the object scripts via sub_080572E0/sub_080565C0/sub_080566E0/sub_080572B8).
 * Fixed this round: the 0xc0 frame (sub_080572B8 takes a 0x34-byte struct, as in sub_08053A70, so fin is struct Fin),
 * the gUnk_03001BD8[0..2] load order and table-load position (block locals w/l/k, u32 n, an explicit byte-offset
 * read), the p[1] extracts (u32 fl: (u8)fl >> 6 and ((u8)fl >> 2) & 0xF give lsls 24 + lsrs 30/26), gUnk_03000BB4 is
 * s8, and the spill-slot order (cnt/p/fl2 at sp+b0/b4/b8 follows declaration order: bit, cnt, v, i, p, fl2, ...).
 * Left: (1) bit lives in r8 in the ROM, r5 here (one mov r8 short, so the pools shift by 2); (2) the cnt loop: the ROM
 * has a u16 i (lsls/lsrs 16 increment), recomputes i * 9 each pass and keeps the entry test as `cmp i, cnt`; a u16 i
 * here folds the entry test to cnt != 0, a u32 i keeps it but strength-reduces i * 9 (and (u16) increments on a u32 i
 * change the frame). Round 10: the ROM stores cnt with a word str (u32 cnt: no code change alone); with u32 cnt a u16 i
 * (function or block scope, for or goto loop) gives the ROM loop (cmp i, cnt kept, i * 9 recomputed, record byte in
 * r8) but spills the sp+0x50 rec pointer of the else arm (frame 0xc4) and shifts registers everywhere (~1480 lines);
 * bit's r8 looks like a reload eviction (ROM uses r5 as the reload register throughout); do-while on bit, u8/s32 bit,
 * fl2 forms: no change.
 * Round 12 (this draft: 180 lines, structure now as the ROM): u32 cnt + u16 i gives the ROM loop (cmp i, cnt kept,
 * i * 9 recomputed) and a do-while(0) on `rec.x00 = q[8] << 8` keeps the 0xc0 frame (the else-arm rec pointer is no
 * longer spilled: 1588 -> 198); an empty asm("" :: "r"(f)) before the x0C stores: 180. The old u32-i draft was 174
 * with i * 9 strength-reduced. Left: bit r5 (ROM r8; the -dg dump shows global alloc puts bit (pseudo 22) in r5 and
 * reload keeps it; in the ROM r5 is the reload register of the cnt `ands` right after bit's set, so bit was presumably
 * evicted there and retry_global_alloc moved it to r8), loop registers (ROM i r6 / f r8 / zero sb; here i r8 / f r6).
 * Beware greedy "gains" from asm on i before the loop: it spills i (emits a load). A `u8 *lv = gUnk_03001BD8`
 * pointer for the [2] tests keeps the address in r4 (1430).
 * Round 13: not worked (time).
 * Round 14: greedy asm("" :: "r"(v)) insertion (v = f, i, q, bit, cnt, p) around the cnt loop: 180 -> 134 raw but
 * only through junk (asm on the uninitialised i / bit spills bit, frame 0xc8): rejected. In the ROM i r6 / f r8 /
 * &rec r5 and cnt reloaded into r5 (r5 is a function-wide spill reg, so bit was evicted from it to r8).
 * Round 15: `asm("" :: "g"(bit))` placed after line ~240 (or at the end) makes bit MEM (stack slot, frame 0xc4) and the
 * cnt ands reload then uses r5 as in the ROM (152 raw, same normalised 24); bit must end in r8, not the stack. Not kept.
 * Round 16: not worked (time spent on the other three).
 * Round 17: dummy "=l" reservations (2 or 3, 0-2 do-while(0) levels) right after the bit set, released after cnt or
 * fl2, to push bit out of LO_REGS into r8 (a LO_REGS pseudo reaches r8 through the alternate class only when r4-r7
 * are all taken): the dummies take r4/r5 (the k local moves to r5, bit to r6/r7) and the frame shifts: 616-1464 raw.
 * Unchanged (180).
 * Round 18 (unchanged, 180 / normalised 24): reload spill regs are chosen per insn (n_spills reset in find_reload_regs:
 * free call-used by number, then free call-saved, then lowest hard_reg_n_uses), so the ROM's r5-everywhere is just
 * "r5 free and r4 taken", i.e. bit is never in r5 there. Raising cnt/p/fl2 priorities with asm "g" uses (1-4 each,
 * after fl2's set) so they take r5-r7 before bit and get evicted: no register for them (166-174, same normalised).
 * ROM detail: `ands r0, r1` (fl2 = 2 & fl, output tied to the constant, fl in r1 not dying) vs ours `ands r1, r0`;
 * `fl2 = 2 & fl` (180), asm "r"/"g"(fl) after the and (164: fl moves to r2 and gets copied). The later
 * `add r1, sp, #0xb8; ldrh r1, [r1]` for snd.x04 = fl2 is a subreg:HI of the spilled fl2 re-read because r0
 * (the cmp's reload) was clobbered by snd.x00; ours keeps r5. Not resolved.
 * Round 19 (unchanged, 180): not worked beyond reading (time on sub_080091A8). Note for next time: asm("" :: "m"(x))
 * is a code-free way to give a local a stack home (found this round), useless here since bit must end in r8.
 */
#include "global.h"

struct Ent {
    u32 x00, x04, x08;
    u16 x0C, pad0E;
    s32 x10, x14, x18, x1C, x20, x24;
    u16 x28, pad2A;
    u32 x2C, x30;
    u16 x34, x36;
    u8 x38, pad39;
    u16 x3A;
    u32 x3C;
    u16 x40, x42, x44, pad46;
    u32 x48, x4C;
};

struct Pos {
    u8 pad[0x10];
    s32 x10, x14;
};

struct Rec {
    u16 x00, x02;
    u32 x04, x08, x0C;
};

struct Snd {
    u32 x00;
    u16 x04;
    u8 x06, x07;
    s32 x08, x0C;
};

struct Evt {
    u32 x00;
    s32 x04, x08;
};

extern u8 gUnk_03001BD8[3];
extern u8 gUnk_03000B80;
extern s8 gUnk_03000BB4;
extern u8 gUnk_03000C28;
extern u8 gUnk_030009D4;
extern s32 gUnk_03001BE8;
extern u32 gUnk_03001938;
extern u16 gKeysPressed;
extern struct Pos *gUnk_03001998;
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;
extern s16 gUnk_08AF43E4[];
extern u8 gUnk_080BACD4[];
extern u8 gUnk_080BADF4[];
extern u8 gUnk_080BADFC[];
extern u8 gUnk_080C833C[];
extern u8 gUnk_080C83A8[];
extern u8 gUnk_080C83B0[];
extern u8 gUnk_08129518[];
extern u8 gUnk_0812953C[];
extern u8 gUnk_08129544[];
extern u8 gUnk_08145E74[];
extern u8 gUnk_08145F28[];
extern u8 gUnk_08145F30[];
extern u8 gUnk_081460B0[];
extern u8 gUnk_081461D0[];
extern u8 gUnk_081461D8[];
extern u8 gUnk_0814E1D8[];
extern u8 gUnk_0814E340[];
extern u8 gUnk_0814E348[];
extern u8 gUnk_081B6180[];
extern u8 gUnk_081B6378[];
extern u8 gUnk_081B6380[];
extern u8 gUnk_08251EC0[];
extern u8 gUnk_08251FE0[];
extern u8 gUnk_08251FE8[];
extern u8 gUnk_08259FE8[];
extern u8 gUnk_0825A00C[];
extern u8 gUnk_0825A014[];
extern u8 gUnk_082EB244[];
extern u8 gUnk_082EB2B0[];
extern u8 gUnk_082EB2B8[];
extern u8 gUnk_082F38F4[];
extern u8 gUnk_082F39F0[];
extern u8 gUnk_082F39F8[];
extern u8 gUnk_082F513C[];
extern u8 gUnk_082F52A4[];
extern u8 gUnk_082F52AC[];
extern u8 gUnk_0843980C[];
extern u8 gUnk_08439A4C[];
extern u8 gUnk_08439A54[];
extern u8 gUnk_0854301C[];
extern u8 gUnk_0854337C[];
extern u8 gUnk_08543384[];
extern u8 gUnk_0859FC1C[];
extern u8 gUnk_0859FD3C[];
extern u8 gUnk_0859FD44[];
extern u8 gUnk_0865F610[];
extern u8 gUnk_0865F700[];
extern u8 gUnk_0865F7F0[];
extern u8 gUnk_0865F8E0[];
extern u8 gUnk_0865F9D0[];
extern u8 gUnk_0865FAC0[];
extern u8 gUnk_0865FBB0[];
extern u8 gUnk_0865FCA0[];
extern u8 gUnk_0865FD90[];
extern u8 gUnk_0865FE80[];

void sub_08055FB8(struct Ent *e);
void sub_080572E0(struct Rec *r);
void sub_080565C0(struct Snd *t);
void sub_080566E0(struct Evt *v);
struct Fin {
    u32 x00;
    u8 pad04[0x30];
};

void sub_080572B8(struct Fin *u);

struct HdrFlags {
    u8 lo:2;
    u8 hi:6;
};

void sub_08053CD0(void)
{
    struct Ent e;
    struct Rec rec;
    struct Snd snd;
    struct Evt evt;
    struct Fin fin;
    u32 bit;
    u32 cnt;
    u8 v;
    u16 i;
    u8 *p;
    u8 fl2;
    s32 s;
    u32 fl;
    u8 idx = 0;

    {
        u8 w = gUnk_03001BD8[0], l = gUnk_03001BD8[1], k = gUnk_03001BD8[2];
        u32 n = l * 2 + w * 48 + k;
        p = (u8 *)(*(s16 *)((u8 *)gUnk_08AF43E4 + n * 2) + (u32)gUnk_08AF43E4);
    }
    fl = p[1];
    bit = (u8)fl >> 6;
    cnt = ((u8)fl >> 2) & 0xF;
    fl2 = fl & 2;
    if (gUnk_03001BD8[2] == 0 && gUnk_03001BE8 <= 0x1B1 && (gKeysPressed & 0xA))
        gUnk_03001938 |= 0x10000;
    if (gUnk_03000C28 != 0 && gUnk_03001BD8[2] != 0 && gUnk_03000BB4 == 0)
        return;
    e.x00 = (u32)gUnk_082EB2B0;
    e.x04 = (u32)gUnk_082EB2B8;
    e.x08 = (u32)gUnk_082EB244;
    e.x0C = idx;
    idx++;
    e.x10 = 0x4800;
    e.x14 = 0x3000;
    e.x18 = 0;
    e.x1C = 0;
    e.x20 = 0;
    e.x24 = 0;
    e.x34 = 0x40;
    e.x36 = 0x20;
    e.x38 = 6;
    e.x3A = 3;
    e.x3C = 0x40;
    e.x40 = 0x20;
    e.x42 = 0x400;
    e.x44 = 0x100;
    if (gUnk_03001BD8[2]) {
            e.x48 = 0xa2;
            e.x4C = 0xfc;
    } else {
            e.x48 = 0x1b2;
            e.x4C = 0x20c;
    }
    sub_08055FB8(&e);
    e.x00 = (u32)gUnk_080C83A8;
    e.x04 = (u32)gUnk_080C83B0;
    e.x08 = (u32)gUnk_080C833C;
    e.x0C = idx;
    idx++;
    e.x10 = 0x4800;
    e.x14 = 0x3000;
    e.x18 = 0;
    e.x1C = 0;
    e.x20 = 0;
    e.x24 = 0;
    e.x34 = 0x20;
    e.x36 = 0x20;
    e.x38 = 6;
    e.x3A = 3;
    e.x3C = 0x40;
    e.x40 = 0x10;
    e.x42 = 0x200;
    e.x44 = 0x80;
    if (gUnk_03001BD8[2]) {
            e.x48 = 0xa2;
            e.x4C = 0xfc;
    } else {
            e.x48 = 0x1b2;
            e.x4C = 0x20c;
    }
    sub_08055FB8(&e);
    if (fl2 == 0) {
        e.x00 = (u32)gUnk_0854337C;
        e.x04 = (u32)gUnk_08543384;
        e.x08 = (u32)gUnk_0854301C;
        e.x0C = idx;
        idx++;
        e.x3C = 0xc;
        if (bit & 1) {
            e.x10 = -0xF000;
            e.x20 = 0x1e0;
            e.x3C = 0xd;
        } else {
            e.x10 = 0xF000;
            e.x20 = -0x1e0;
        }
        e.x14 = 0;
        e.x18 = 0;
        e.x1C = 0;
        e.x24 = 0;
        e.x34 = 0x20;
        e.x36 = 0x20;
        e.x38 = 6;
        e.x3A = 0x18;
        e.x40 = 0x20;
        e.x42 = 0x400;
        e.x44 = 0x100;
        if (gUnk_03001BD8[2]) {
                e.x48 = 0x40;
                e.x4C = 0xc0;
        } else {
                e.x48 = 0x150;
                e.x4C = 0x1d0;
        }
        sub_08055FB8(&e);
    }
    v = gUnk_03001BD8[2];
    if (v == 0) {
        s = (s8)gUnk_03000B80;
        if (s == 1) {
        e.x00 = (u32)gUnk_0812953C;
        e.x04 = (u32)gUnk_08129544;
        e.x08 = (u32)gUnk_08129518;
        e.x0C = idx;
        idx++;
        e.x10 = 0x7000;
        e.x18 = 0x7000;
        e.x14 = 0x4800;
        e.x1C = 0x4800;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x10;
        e.x36 = 0x10;
        e.x38 = 8;
        e.x3A = s;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865FBB0;
        e.x30 = (u32)gUnk_0865FCA0;
        e.x40 = 4;
        e.x42 = 0x80;
        e.x44 = 0x20;
        e.x48 = 0xfc;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_0812953C;
        e.x04 = (u32)gUnk_08129544;
        e.x08 = (u32)gUnk_08129518;
        e.x0C = idx;
        idx++;
        e.x10 = 0x7000;
        e.x18 = 0x7000;
        e.x14 = 0x4800;
        e.x1C = 0x4800;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x10;
        e.x36 = 0x10;
        e.x38 = 0xa;
        e.x3A = s;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865F9D0;
        e.x30 = (u32)gUnk_0865FAC0;
        e.x40 = 4;
        e.x42 = 0x80;
        e.x44 = 0x20;
        e.x48 = 0xfc;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_0859FD3C;
        e.x04 = (u32)gUnk_0859FD44;
        e.x08 = (u32)gUnk_0859FC1C;
        e.x0C = idx;
        idx++;
        e.x10 = 0x7000;
        e.x18 = 0x7000;
        e.x14 = 0x4800;
        e.x1C = 0x4800;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x10;
        e.x36 = 0x10;
        e.x38 = 0xf;
        e.x3A = 8;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865F7F0;
        e.x30 = (u32)gUnk_0865F8E0;
        e.x40 = 8;
        e.x42 = 0x100;
        e.x44 = 0x40;
        e.x48 = 0xfc;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_082F52A4;
        e.x04 = (u32)gUnk_082F52AC;
        e.x08 = (u32)gUnk_082F513C;
        e.x0C = idx;
        idx++;
        e.x10 = 0x7000;
        e.x18 = 0x7000;
        e.x14 = 0x4800;
        e.x1C = 0x4800;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x10;
        e.x36 = 0x10;
        e.x38 = 2;
        e.x3A = 0xa;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865F7F0;
        e.x30 = (u32)gUnk_0865F8E0;
        e.x40 = 4;
        e.x42 = 0x80;
        e.x44 = 0x20;
        e.x48 = 0x101;
        e.x4C = 0x13d;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_0812953C;
        e.x04 = (u32)gUnk_08129544;
        e.x08 = (u32)gUnk_08129518;
        e.x0C = idx;
        idx++;
        e.x10 = 0x7000;
        e.x18 = 0x7000;
        e.x14 = 0x4800;
        e.x1C = 0x4800;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x10;
        e.x36 = 0x10;
        e.x38 = 9;
        e.x3A = s;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865FD90;
        e.x30 = (u32)gUnk_0865FE80;
        e.x40 = 4;
        e.x42 = 0x80;
        e.x44 = 0x20;
        e.x48 = 0xfc;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        } else {
        e.x00 = (u32)gUnk_0812953C;
        e.x04 = (u32)gUnk_08129544;
        e.x08 = (u32)gUnk_08129518;
        e.x0C = idx;
        idx++;
        e.x10 = 0x7000;
        e.x18 = 0x7000;
        e.x14 = 0x4800;
        e.x1C = 0x4800;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x10;
        e.x36 = 0x10;
        e.x38 = 8;
        e.x3A = 1;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865F610;
        e.x30 = (u32)gUnk_0865F700;
        e.x40 = 4;
        e.x42 = 0x80;
        e.x44 = 0x20;
        e.x48 = 0xfc;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_082F39F0;
        e.x04 = (u32)gUnk_082F39F8;
        e.x08 = (u32)gUnk_082F38F4;
        e.x0C = idx;
        idx++;
        e.x10 = 0x7000;
        e.x18 = 0x7000;
        e.x14 = 0x4800;
        e.x1C = 0x4800;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x10;
        e.x36 = 0x10;
        e.x38 = 2;
        e.x3A = 7;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865F7F0;
        e.x30 = (u32)gUnk_0865F8E0;
        e.x40 = 4;
        e.x42 = 0x80;
        e.x44 = 0x20;
        e.x48 = 0xfc;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_0812953C;
        e.x04 = (u32)gUnk_08129544;
        e.x08 = (u32)gUnk_08129518;
        e.x0C = idx;
        idx++;
        e.x10 = 0x7000;
        e.x18 = 0x7000;
        e.x14 = 0x4800;
        e.x1C = 0x4800;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x10;
        e.x36 = 0x10;
        e.x38 = 0xa;
        e.x3A = 1;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865F9D0;
        e.x30 = (u32)gUnk_0865FAC0;
        e.x40 = 4;
        e.x42 = 0x80;
        e.x44 = 0x20;
        e.x48 = 0xfc;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_08439A4C;
        e.x04 = (u32)gUnk_08439A54;
        e.x08 = (u32)gUnk_0843980C;
        e.x0C = idx;
        idx++;
        e.x10 = 0x6800;
        e.x18 = 0x6800;
        e.x14 = 0x4000;
        e.x1C = 0x4000;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x20;
        e.x36 = 0x20;
        e.x38 = 7;
        e.x3A = 0x10;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865FBB0;
        e.x30 = (u32)gUnk_0865FCA0;
        e.x40 = 0x20;
        e.x42 = 0x400;
        e.x44 = 0x100;
        e.x48 = 0xfc;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_0812953C;
        e.x04 = (u32)gUnk_08129544;
        e.x08 = (u32)gUnk_08129518;
        e.x0C = idx;
        idx++;
        e.x10 = 0x7000;
        e.x18 = 0x7000;
        e.x14 = 0x4800;
        e.x1C = 0x4800;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x10;
        e.x36 = 0x10;
        e.x38 = 9;
        e.x3A = 1;
        e.x3C = 0x240;
        e.x28 = 0x3c;
        e.x2C = (u32)gUnk_0865FD90;
        e.x30 = (u32)gUnk_0865FE80;
        e.x40 = 4;
        e.x42 = 0x80;
        e.x44 = 0x20;
        e.x48 = 0xfc;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        }
        e.x00 = (u32)gUnk_080BADF4;
        e.x04 = (u32)gUnk_080BADFC;
        e.x08 = (u32)gUnk_080BACD4;
        e.x0C = idx;
        idx++;
        e.x10 = -0x9800;
        e.x18 = 0x5800;
        e.x14 = 0x2000;
        e.x1C = 0x2000;
        e.x20 = 0x1e0;
        e.x24 = 0;
        e.x34 = 0x40;
        e.x36 = 0x40;
        e.x38 = 3;
        e.x3A = 8;
        e.x3C = 0x44;
        e.x40 = 0x40;
        e.x42 = 0x800;
        e.x44 = 0x200;
        e.x48 = 0;
        e.x4C = 0x80;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_08251FE0;
        e.x04 = (u32)gUnk_08251FE8;
        e.x08 = (u32)gUnk_08251EC0;
        e.x0C = idx;
        idx++;
        e.x10 = -0x9800;
        e.x18 = 0x5800;
        e.x14 = 0x2000;
        e.x1C = 0x2000;
        e.x20 = 0x1e0;
        e.x24 = 0;
        e.x34 = 0x40;
        e.x36 = 0x40;
        e.x38 = 6;
        e.x3A = 8;
        e.x3C = 0x44;
        e.x40 = 0x80;
        e.x42 = 0x1000;
        e.x44 = 0x400;
        e.x48 = 0;
        e.x4C = 0x80;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_081461D0;
        e.x04 = (u32)gUnk_081461D8;
        e.x08 = (u32)gUnk_081460B0;
        e.x0C = idx;
        idx++;
        e.x10 = 0x5800;
        e.x18 = 0x5800;
        e.x14 = 0x2000;
        e.x1C = 0x2000;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x40;
        e.x36 = 0x40;
        e.x38 = 6;
        e.x3A = 8;
        e.x3C = 0x40;
        e.x40 = 0x80;
        e.x42 = 0x1000;
        e.x44 = 0x400;
        e.x48 = 0x80;
        e.x4C = 0xb4;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_0814E340;
        e.x04 = (u32)gUnk_0814E348;
        e.x08 = (u32)gUnk_0814E1D8;
        e.x0C = idx;
        idx++;
        e.x10 = 0x6800;
        e.x18 = 0x6800;
        e.x14 = 0x4000;
        e.x1C = 0x4000;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x20;
        e.x36 = 0x20;
        e.x38 = 6;
        e.x3A = 0xa;
        e.x3C = 0x40;
        e.x40 = 0x20;
        e.x42 = 0x400;
        e.x44 = 0x100;
        e.x48 = 0xb4;
        e.x4C = 0x104;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_0825A00C;
        e.x04 = (u32)gUnk_0825A014;
        e.x08 = (u32)gUnk_08259FE8;
        e.x0C = idx;
        idx++;
        e.x10 = 0x5800;
        e.x18 = 0x5800;
        e.x14 = 0x4000;
        e.x1C = 0x4000;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x40;
        e.x36 = 0x20;
        e.x38 = 6;
        e.x3A = 1;
        e.x3C = 0x40;
        e.x40 = 0x40;
        e.x42 = 0x800;
        e.x44 = 0x200;
        e.x48 = 1;
        e.x4C = 0x80;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_0825A00C;
        e.x04 = (u32)gUnk_0825A014;
        e.x08 = (u32)gUnk_08259FE8;
        e.x0C = idx;
        idx++;
        e.x10 = 0x5800;
        e.x18 = 0x5800;
        e.x14 = 0x4000;
        e.x1C = 0x4000;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x40;
        e.x36 = 0x20;
        e.x38 = 6;
        e.x3A = 1;
        e.x3C = 0x40;
        e.x40 = 0x40;
        e.x42 = 0x800;
        e.x44 = 0x200;
        e.x48 = 0x104;
        e.x4C = 0x138;
        sub_08055FB8(&e);
        e.x00 = (u32)gUnk_0825A00C;
        e.x04 = (u32)gUnk_0825A014;
        e.x08 = (u32)gUnk_08259FE8;
        e.x0C = idx;
        idx++;
        e.x10 = 0x5800;
        e.x18 = gUnk_03001998->x10 - (gUnk_030012A0 << 7);
        e.x14 = 0x4000;
        e.x1C = gUnk_03001998->x14 - (gUnk_03001710 << 7);
        e.x20 = (gUnk_03001998->x10 - (gUnk_030012A0 << 7) - 0x5800) >> 6;
        e.x24 = (gUnk_03001998->x14 - (gUnk_03001710 << 7) - 0x4000) >> 6;
        e.x34 = 0x40;
        e.x36 = 0x20;
        e.x38 = 6;
        e.x3A = 1;
        e.x3C = 0x44;
        e.x40 = 0x40;
        e.x42 = 0x800;
        e.x44 = 0x200;
        e.x48 = 0x138;
        e.x4C = 0x178;
        sub_08055FB8(&e);
    }
    e.x00 = (u32)gUnk_08145F28;
    e.x04 = (u32)gUnk_08145F30;
    e.x08 = (u32)gUnk_08145E74;
    e.x0C = idx;
    idx++;
    e.x10 = 0x1000;
    e.x18 = 0x1000;
    e.x14 = 0;
    e.x1C = 0;
    e.x20 = 0;
    e.x24 = 0;
    e.x34 = 0x10;
    e.x36 = 0x10;
    e.x38 = 6;
    e.x3A = 5;
    e.x3C = 0x20;
    e.x40 = 4;
    e.x42 = 0x80;
    e.x44 = 0x20;
    if (gUnk_03001BD8[2]) {
            e.x48 = 0x52;
            e.x4C = 0xd7;
    } else {
            e.x48 = 0x178;
            e.x4C = 0x1fd;
    }
    sub_08055FB8(&e);
    e.x00 = (u32)gUnk_081B6378;
    e.x04 = (u32)gUnk_081B6380;
    e.x08 = (u32)gUnk_081B6180;
    e.x0C = idx;
    idx++;
    e.x10 = 0x1000;
    e.x18 = 0x1000;
    e.x14 = 0;
    e.x1C = 0;
    e.x20 = 0;
    e.x24 = 0;
    e.x34 = 0x20;
    e.x36 = 0x20;
    e.x38 = 6;
    e.x3A = 0xe;
    e.x3C = 0x20;
    e.x40 = 0x20;
    e.x42 = 0x400;
    e.x44 = 0x100;
    if (gUnk_03001BD8[2]) {
            e.x48 = 0x52;
            e.x4C = 0xd7;
    } else {
            e.x48 = 0x178;
            e.x4C = 0x1fd;
    }
    sub_08055FB8(&e);
    if (gUnk_03001BD8[2] == 0) {
        e.x00 = (u32)gUnk_0825A00C;
        e.x04 = (u32)gUnk_0825A014;
        e.x08 = (u32)gUnk_08259FE8;
        e.x0C = idx;
        idx++;
        e.x10 = 0;
        e.x18 = 0;
        e.x14 = 0;
        e.x1C = 0;
        e.x20 = 0;
        e.x24 = 0;
        e.x34 = 0x40;
        e.x36 = 0x20;
        e.x38 = 6;
        e.x3A = 1;
        e.x3C = 0x20;
        e.x40 = 0x40;
        e.x42 = 0x800;
        e.x44 = 0x200;
        e.x48 = 0x178;
        e.x4C = 0x1fd;
        sub_08055FB8(&e);
    }
    if (gUnk_03001BD8[2] != 0 && gUnk_03000BB4 == 0) {
        for (i = 0; i < cnt; i++) {
            u8 *q = p + i * 9;
            u8 f = q[2];
            do { rec.x00 = q[8] << 8; } while (0);
            rec.x00 |= q[7];
            rec.x02 = q[10] << 8;
            rec.x02 |= q[9];
            rec.x04 = 0;
            rec.x04 = (f >> 7) ? 2 : 1;
            switch ((f >> 5) & 3) {
            case 1: rec.x04 |= 8; break;
            case 2: rec.x04 |= 0x10; break;
            case 3: rec.x04 |= 0x20; break;
            }
            q = p + i * 9;
            rec.x08 = q[4] << 8;
            rec.x08 |= q[3];
            asm("" :: "r"(f));
            rec.x0C = q[6] << 8;
            rec.x0C |= q[5];
            sub_080572E0(&rec);
        }
    } else {
        rec.x00 = 0;
        rec.x02 = 0;
        rec.x04 = 0x22;
        rec.x08 = 0;
        rec.x0C = 1;
        sub_080572E0(&rec);
        rec.x00 = 0;
        rec.x02 = 0;
        rec.x04 = 0x11;
        if (gUnk_03001BD8[2]) {
            rec.x08 = 0x84;
            rec.x0C = 0xa2;
        } else {
            rec.x08 = 0x194;
            rec.x0C = 0x1b2;
        }
        sub_080572E0(&rec);
        rec.x00 = 0;
        rec.x02 = 0;
        rec.x04 = 9;
        if (gUnk_03001BD8[2]) {
            rec.x08 = 0xb1;
            rec.x0C = 0xcf;
        } else {
            rec.x08 = 0x1c1;
            rec.x0C = 0x1df;
        }
        sub_080572E0(&rec);
    }
    if (gUnk_03001BD8[2] == 0) {
        snd.x00 = 0x55;
        snd.x04 = 0;
        snd.x06 = 0;
        snd.x07 = 0xc;
        snd.x08 = 0xb7;
        snd.x0C = 0x208;
        sub_080565C0(&snd);
        snd.x00 = 0x86;
        snd.x04 = 0;
        snd.x06 = 0;
        snd.x07 = 0xc;
        snd.x08 = 0x104;
        snd.x0C = 0x208;
        sub_080565C0(&snd);
    }
    snd.x00 = 0x5a;
    snd.x04 = 0;
    snd.x06 = 0;
    snd.x07 = 0xb;
    if (gUnk_03001BD8[2]) {
        snd.x08 = 0xac;
        snd.x0C = 0xfc;
    } else {
        snd.x08 = 0x1bc;
        snd.x0C = 0x20c;
    }
    sub_080565C0(&snd);
    if (gUnk_03001BD8[2] == 0) {
        snd.x00 = 0xea;
        snd.x04 = 0;
        snd.x06 = 1;
        snd.x07 = 0xc;
        snd.x08 = 0;
        snd.x0C = 0x80;
        sub_080565C0(&snd);
    }
    if (fl2 == 0) {
        snd.x00 = 0x12;
        snd.x04 = fl2;
        snd.x06 = 1;
        snd.x07 = 0xd;
        if (gUnk_03001BD8[2]) {
            snd.x08 = 0x9a;
            snd.x0C = 0xc0;
        } else {
            snd.x08 = 0x1aa;
            snd.x0C = 0x1d0;
        }
        sub_080565C0(&snd);
    }
    snd.x00 = 0x88;
    snd.x04 = 0;
    snd.x06 = 0;
    snd.x07 = 0xb;
    if (gUnk_03001BD8[2]) {
        snd.x08 = 0x52;
        snd.x0C = 0xfc;
    } else {
        snd.x08 = 0x178;
        snd.x0C = 0x20c;
    }
    sub_080565C0(&snd);
    if (fl2 == 0) {
        evt.x00 = 2;
        if (gUnk_03001BD8[2]) {
            evt.x04 = 0;
            evt.x08 = 0xc0;
        } else {
            evt.x04 = 0;
            evt.x08 = 0x1d0;
        }
        sub_080566E0(&evt);
    }
    if (gUnk_030009D4 == 0) {
        evt.x00 = 4;
        if (gUnk_03001BD8[2]) {
            evt.x04 = 0;
            evt.x08 = 0;
        } else {
            evt.x04 = 0;
            evt.x08 = 0x180;
        }
        sub_080566E0(&evt);
    }
    if (gUnk_03001BD8[2])
        fin.x00 = 0xfc;
    else
        fin.x00 = 0x20c;
    sub_080572B8(&fin);
}
