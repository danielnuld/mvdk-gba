/* Functions matched while setting up the toolchain (agbcc -mthumb-interwork -O2 -fhex-asm): to be regrouped by
 * the game's own source files once those are known. */
#include "global.h"

extern u8 gUnk_03000A10[];
extern u32 gUnk_03000B54;
extern struct { u8 pad[0x10]; u16 x10; } gUnk_03000D20;
extern u8 gUnk_03001A70[];
extern struct { u8 pad[0x8C]; u32 x8C; } gUnk_03001E50;

void sub_080382A8(void);
void sub_08033CE0(void);
void sub_08033D1C(void);
void sub_08029CDC(u16, u16, u16);

/* 080064A0: the address 0x20 + the u16 at +0x1C past p */
u8 *sub_080064A0(u8 *p)
{
    return p + (*(u16 *)(p + 0x1C) + 0x20);
}

void sub_08014880(void)
{
    sub_080382A8();
}

void sub_08033CD0(void)
{
    sub_08033CE0();
    sub_08033D1C();
}

void sub_0800EF0C(void)
{
    gUnk_03000A10[0x30] = 0;
}

void sub_0801BAC4(void)
{
    gUnk_03000B54++;
}

void sub_0802C1B0(void)
{
    gUnk_03000D20.x10 = 0x400;
}

void sub_080424F8(void)
{
    gUnk_03001A70[0x15] = 0;
    gUnk_03001A70[0x17] = 0;
    gUnk_03001A70[0x18] = 0;
}

void sub_080714A8(void)
{
    gUnk_03001E50.x8C = 0;
}

void sub_08029C9C(u8 *p)
{
    sub_08029CDC(*(u16 *)(p + 0x30), *(u16 *)(p + 0x32), *(u16 *)(p + 0x34));
}

extern u32 gUnk_03000924;
extern u8 gUnk_030009FC;
extern u32 gUnk_03000BCC;
extern struct { u8 pad[4]; u32 x4; } gUnk_03000C30;
extern struct { u8 pad[0x20]; u32 x20; } gUnk_03000C40;
extern u16 gUnk_0300015A;
extern struct { u8 pad[0x1C]; u32 x1C; } gUnk_03000170;
extern struct { u8 pad[0x1C]; u32 x1C; } gUnk_030001E8;
extern struct { u8 pad[0x6C]; u32 x6C; } gUnk_03000210;
extern u16 gUnk_03001700;
extern struct { u8 x0, x1; } gUnk_030017A0;
extern u8 gUnk_03001B90;
extern u32 gUnk_03001F18;

void sub_080088F0(void);
void sub_08038B18(void);
void sub_08071C24(void);
void sub_0802F06C(void);
void sub_0803800C(void);
void sub_0804C5FC(void);
void sub_08052A64(void);
void sub_08011428(u32);
void sub_08033D30(void);
void sub_08032FB0(void);
void sub_08033D58(void);
void sub_0800F060(void);

void sub_0800EEC0(void) {}
void sub_0800EEC4(void) {}
void sub_0801BAD4(void) {}
void sub_08034138(void) {}
void sub_08057324(void) {}
void sub_0806C2C0(void) {}

/* BIOS calls (GBATEK "BIOS Functions"): the arguments are already in r0-r2 */
void CpuSet(const void *src, void *dst, u32 control)
{
    asm("swi 0xB");
}

void LZ77UnCompVram(const void *src, void *dst)
{
    asm("swi 0x12");
}

void LZ77UnCompWram(const void *src, void *dst)
{
    asm("swi 0x11");
}

void sub_0801BEBC(void) { sub_080088F0(); }
void sub_0801BEC8(void) { sub_0800F060(); }
void sub_0802AA1C(void) { sub_08038B18(); }
void sub_0802AA90(void) { sub_080088F0(); }
void sub_0802B780(void) { sub_08038B18(); }
void sub_0802B78C(void) { sub_080088F0(); }
void sub_0802D5FC(void) { sub_08071C24(); }
void sub_0802F060(void) { sub_0802F06C(); }
void sub_080382A8(void) { sub_0803800C(); }
void sub_0804F89C(void) { sub_0804C5FC(); }
void sub_080534B0(void) { sub_08052A64(); }
void sub_08029190(void) { sub_08011428(0); }

void sub_08033D1C(void)
{
    sub_08033D30();
    sub_08032FB0();
    sub_08033D58();
}

void sub_08006A00(void) { gUnk_03000924 = 0; }
void sub_08008CE4(void) { gUnk_030009FC = 0; }
void sub_0801500C(u32 x) { gUnk_03000BCC = x; }
void sub_0802BA94(void) { gUnk_03000C30.x4 = 0; }
void sub_0802BC98(void) { gUnk_03000C40.x20 = 0; }
void sub_0802BF1C(void) { gUnk_0300015A = 0; }
void sub_0802D1D0(void) { gUnk_03000170.x1C = 0; }
void sub_0803109C(void) { gUnk_030001E8.x1C = 0; }
void sub_080317F8(void) { gUnk_03000210.x6C = 0; }
void sub_08033EBC(void) { gUnk_03001700 = 0; }
void sub_08037FE8(void) { gUnk_030017A0.x1 = 0; }
u8 sub_0804F1DC(void) { return gUnk_03001B90; }
void sub_0807229C(void) { gUnk_03001F18 = 0; }
void sub_0800F000(void) { gUnk_03000A10[0x44] = 0; }
void sub_0800F060(void) { gUnk_03000A10[0xD6] = 0; }

extern u32 (*gUnk_03000964)(u32, u32, u32, u32);
void sub_0801F554(u32, u32, u32, u32, u32);
void sub_08024E5C(u32, u32, u32, u32, u32);

u32 sub_080066FC(u32 a, u32 b, u32 c, u32 d) { return gUnk_03000964(a, b, c, d); }

void sub_0800EF1C(void)
{
    gUnk_03000A10[0x37] = 0;
    gUnk_03000A10[0x38] = 0;
}

/* forwarders, the fifth argument on the stack */
void sub_08021D8C(u32 a, u32 b, u32 c, u32 d, u32 e) { sub_0801F554(a, b, c, d, e); }
void sub_08021DA0(u32 a, u32 b, u32 c, u32 d, u32 e) { sub_0801F554(a, b, c, d, e); }
void sub_08021DB4(u32 a, u32 b, u32 c, u32 d, u32 e) { sub_0801F554(a, b, c, d, e); }
void sub_08027DD0(u32 a, u32 b, u32 c, u32 d, u32 e) { sub_08024E5C(a, b, c, d, e); }
void sub_08027DE4(u32 a, u32 b, u32 c, u32 d, u32 e) { sub_08024E5C(a, b, c, d, e); }
void sub_08027DF8(u32 a, u32 b, u32 c, u32 d, u32 e) { sub_08024E5C(a, b, c, d, e); }
void sub_08027E0C(u32 a, u32 b, u32 c, u32 d, u32 e) { sub_08024E5C(a, b, c, d, e); }
