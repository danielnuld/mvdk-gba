/* NONMATCHING: registers only (pointer regs in the key-repeat loop: gKeysHeld ptr wants ip, ours r6/r7; ip set in the replay branch) */
#include "global.h"

extern u16 gKeysHeld;
extern u16 gKeysPressed;
extern s32 gUnk_030009C0;
extern u16 gUnk_030002AA;
extern u32 gUnk_03001938;
extern s8 gUnk_03000B80;
extern u8 gUnk_03001740;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;
extern u8 gUnk_03000BB4;
extern u8 gUnk_03000C28;
extern s32 gUnk_03000B54;
extern u16 gUnk_03001708;
extern u8 gUnk_030012B0[16];

u16 sub_0806C2C4(void);
void sub_080070E8(u32, u32);
void sub_080720AC(void);
void sub_08071C24(void);
void sub_08033024(void);
void sub_08033148(void);

#define KEYS_RESET(k) ((((k) & 0xC) == 0xC) ? (((k) & 1) ? ((k) & 2) : 0) : 0)

static inline u8 CheckReset(void)
{
    if (KEYS_RESET(gKeysHeld) && gUnk_030009C0 != 7 && gUnk_030009C0 != 0x22) {
        sub_080070E8(7, 1);
        gUnk_03000B80 = 0;
        gUnk_03000B58 = 0;
        gUnk_03000B74 = 0;
        gUnk_03000BB4 = 0;
        sub_080720AC();
        sub_08071C24();
        return 1;
    }
    return 0;
}

void sub_080331FC(void)
{
    u32 keys = (u32)(~*(volatile u16 *)0x04000130 << 22) >> 22;
    u32 flags;
    s32 i;
    u8 r;

    if (gUnk_030009C0 == 5 || gUnk_030009C0 == 2)
        gKeysHeld = gUnk_030002AA;
    flags = gUnk_03001938;
    if (flags & 0x400) {
        gKeysPressed = keys & ~gKeysHeld;
        gKeysHeld = keys;
        if (KEYS_RESET(keys) && gUnk_030009C0 != 7) {
            gUnk_03001938 = flags & ~0x400;
        } else {
            u16 k = 0;
            if (gUnk_03000B80 == 5)
                k = sub_0806C2C4();
            gKeysPressed = k & ~gKeysHeld;
            gKeysHeld = k;
        }
    } else {
        u16 p = keys & ~gKeysHeld;
        gKeysPressed = p;
        gKeysHeld = keys;
        if (gUnk_03001740 == 0 && p == 0 && keys == 0)
            gUnk_03001740 = 1;
    }

    r = CheckReset();
    if (r)
        return;

    if (gUnk_030009C0 == 5) {
        gUnk_030002AA = gKeysHeld;
        sub_08033024();
    } else if (gUnk_030009C0 == 2) {
        gUnk_030002AA = gKeysHeld;
        sub_08033148();
    } else if (gUnk_03000C28 != 0) {
        gKeysPressed = gKeysHeld = 0;
    } else if (gUnk_030009C0 == 0xD && gUnk_03000B54 <= 10) {
        gKeysPressed = gKeysHeld = 0;
    }

    gUnk_03001708 = 0;
    for (i = 0; i <= 15; i++) {
        u32 bit = (0x10000u << i) >> 16;
        if (gKeysPressed & bit)
            gUnk_03001708 |= bit;
        if (gKeysHeld & bit) {
            if (--gUnk_030012B0[i] == 0) {
                gUnk_030012B0[i] = 6;
                gUnk_03001708 |= bit;
            }
        } else {
            gUnk_030012B0[i] = 0x14;
        }
    }
}
