/* NONMATCHING: all the code and lower registers match now (620 -> 120 diff lines: xA0 test as if (S.xA0 != 0) {beep part} else {press part}, PRESS_SND as a bare if, which also fixed the a/b r7/r6 swap). Left: the gcse reaching registers of &gUnk_03001D70 and &gUnk_03001E20 swap r8/sb (ROM: ST=r8, S=sb). Both get global priority 0 (huge live length), so the lower pseudo wins r8; the pseudos are made in hash-bucket order, and the hash of the pool loads follows the .LC label order (S is .LC0, ST .LC1, hash 57/58 of 347). Pointer locals for S/ST: worse */
#include "player.h"

struct S {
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
    u8 pad_84[2];
    u16 x86;
    u8 pad_88[2];
    u16 x8A;
    u16 x8C;
    u8 pad_8E[2];
    u32 x90;
    u16 x94;
    u16 x96;
    u16 x98;
    u8 pad_9A[2];
    u16 x9C;
    u16 x9E;
    u8 xA0;
};

extern struct S gUnk_03001D70;
extern u32 gUnk_03001E20[6];
extern u32 gUnk_03001938;
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern struct Player *gUnk_030019AC;
#define S gUnk_03001D70
#define ST gUnk_03001E20
extern u8 gUnk_082F241C[];
extern u8 gUnk_082F3350[];
extern u8 gUnk_082F2648[];
extern u8 gUnk_082F2AA0[];
extern u8 gUnk_082F2EF8[];
extern u8 gUnk_082F357C[];
extern u8 gUnk_082F2874[];
extern u8 gUnk_082F2CCC[];
extern u8 gUnk_082F3124[];
extern u8 gUnk_082F2014[];
extern u8 gUnk_082F20C0[];
extern u8 gUnk_082F216C[];
extern u8 gUnk_082F2218[];
extern u8 gUnk_082F22C4[];
extern u8 gUnk_082F2370[];
extern u8 gUnk_082F37A8[];
extern u8 gUnk_082F2414[];
extern u8 gUnk_082F200C[];
extern u8 gUnk_082F2210[];

extern u8 gUnk_082F2CC4[];
extern u8 gUnk_082F311C[];
extern u8 gUnk_082F3574[];
extern u8 gUnk_082F286C[];
extern u8 gUnk_082F3348[];
extern u8 gUnk_082F2640[];
extern u8 gUnk_082F2A98[];
extern u8 gUnk_082F2EF0[];
extern u8 gUnk_082F2164[];
extern u8 gUnk_082F20B8[];
extern u8 gUnk_082F2368[];
extern u8 gUnk_082F22BC[];

/* one direction: state s of the slot, key bit k, source index/table for the "pressed" case */
#define BEEP() sub_08071990(0x66, 8, 0x10, 0x40, 0, 0x80, 0)
#define PRESS_SND(a) if ((a) && !(gUnk_03001938 & 0x800)) sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0)

void sub_0806D1AC(u16 a, u16 b)
{
    if (S.x9C != 0xFFFF) {
        if (ST[0] == 1) { S.x6C = S.a[6]; S.x70 = (u32)gUnk_082F2CC4; }
        else if (ST[1] == 1) { S.x6C = S.a[7]; S.x70 = (u32)gUnk_082F311C; }
        else if (ST[2] == 1) { S.x6C = S.a[4]; S.x70 = (u32)gUnk_082F3574; }
        else if (ST[3] == 1) { S.x6C = S.a[5]; S.x70 = (u32)gUnk_082F286C; }
        else if (ST[0] == 2) {
            if (S.x9E < 5) { S.x6C = S.a[6]; S.x70 = (u32)gUnk_082F2CC4; }
            else { S.x6C = S.x2C; S.x70 = (u32)gUnk_082F2414; }
        } else if (ST[1] == 2) {
            if (S.x9E < 5) { S.x6C = S.a[7]; S.x70 = (u32)gUnk_082F311C; }
            else { S.x6C = S.x2C; S.x70 = (u32)gUnk_082F2414; }
        } else if (ST[2] == 2) {
            if (S.x9E < 5) { S.x6C = S.a[4]; S.x70 = (u32)gUnk_082F3574; }
            else { S.x6C = S.x2C; S.x70 = (u32)gUnk_082F2414; }
        } else if (ST[3] == 2) {
            if (S.x9E < 5) { S.x6C = S.a[5]; S.x70 = (u32)gUnk_082F286C; }
            else { S.x6C = S.x2C; S.x70 = (u32)gUnk_082F2414; }
        } else if ((b & 0x40) && ST[2] != 3) {
            if (S.xA0) { if (S.x9E == 0) BEEP();
                if (S.x9E < 5) { S.x6C = S.a[0]; S.x70 = (u32)gUnk_082F3348; }
                else { S.x6C = S.x2C; S.x70 = (u32)gUnk_082F2414; } }
            else { PRESS_SND(a & 0x40); S.x6C = S.a[0]; S.x70 = (u32)gUnk_082F3348; }
        } else if ((b & 0x80) && ST[3] != 3) {
            if (S.xA0) { if (S.x9E == 0) BEEP();
                if (S.x9E < 5) { S.x6C = S.a[1]; S.x70 = (u32)gUnk_082F2640; }
                else { S.x6C = S.x2C; S.x70 = (u32)gUnk_082F2414; } }
            else { PRESS_SND(a & 0x80); S.x6C = S.a[1]; S.x70 = (u32)gUnk_082F2640; }
        } else if ((b & 0x20) && ST[0] != 3) {
            if (S.xA0) { if (S.x9E == 0) BEEP();
                if (S.x9E < 5) { S.x6C = S.a[2]; S.x70 = (u32)gUnk_082F2A98; }
                else { S.x6C = S.x2C; S.x70 = (u32)gUnk_082F2414; } }
            else { PRESS_SND(a & 0x20); S.x6C = S.a[2]; S.x70 = (u32)gUnk_082F2A98; }
        } else if ((b & 0x10) && ST[1] != 3) {
            if (S.xA0) { if (S.x9E == 0) BEEP();
                if (S.x9E < 5) { S.x6C = S.a[3]; S.x70 = (u32)gUnk_082F2EF0; }
                else { S.x6C = S.x2C; S.x70 = (u32)gUnk_082F2414; } }
            else { PRESS_SND(a & 0x10); S.x6C = S.a[3]; S.x70 = (u32)gUnk_082F2EF0; }
        } else { S.x6C = S.x2C; S.x70 = (u32)gUnk_082F2414; }

        if (ST[4] == 1) { S.x74 = S.a[10]; S.x78 = (u32)gUnk_082F2164; }
        else if (ST[4] == 2) {
            if (S.x9E < 5) { S.x74 = S.a[10]; S.x78 = (u32)gUnk_082F2164; }
            else { S.x74 = S.a[8]; S.x78 = (u32)gUnk_082F200C; }
        } else if ((b & 1) && ST[4] != 3) {
            if (S.xA0) { if (S.x9E == 0) BEEP();
                if (S.x9E < 5) { S.x74 = S.a[9]; S.x78 = (u32)gUnk_082F20B8; }
                else { S.x74 = S.a[8]; S.x78 = (u32)gUnk_082F200C; } }
            else { PRESS_SND(a & 1); S.x74 = S.a[9]; S.x78 = (u32)gUnk_082F20B8; }
        } else { S.x74 = S.a[8]; S.x78 = (u32)gUnk_082F200C; }

        if (ST[5] == 1) { S.x7C = S.a[13]; S.x80 = (u32)gUnk_082F2368; }
        else if (ST[5] == 2) {
            if (S.x9E < 5) { S.x7C = S.a[13]; S.x80 = (u32)gUnk_082F2368; }
            else { S.x7C = S.a[11]; S.x80 = (u32)gUnk_082F2210; }
        } else if ((b & 2) && ST[5] != 3) {
            if (S.xA0) { if (S.x9E == 0) BEEP();
                if (S.x9E < 5) { S.x7C = S.a[12]; S.x80 = (u32)gUnk_082F22BC; }
                else { S.x7C = S.a[11]; S.x80 = (u32)gUnk_082F2210; } }
            else { PRESS_SND(a & 2); S.x7C = S.a[12]; S.x80 = (u32)gUnk_082F22BC; }
        } else { S.x7C = S.a[11]; S.x80 = (u32)gUnk_082F2210; }
    }
    if (S.xA0 != 0 || ST[2] == 2 || ST[3] == 2 || ST[0] == 2 || ST[1] == 2 || ST[4] == 2 || ST[5] == 2) {
        if (S.x9E == 0) BEEP();
        S.x9E++;
        if (S.x9E > 9) S.x9E = 0;
    }
}
