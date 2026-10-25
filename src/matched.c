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
