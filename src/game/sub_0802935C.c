/* the dead (x20 & 3) test: an if/else storing the same DISPCNT value in both arms; cross-jumping and jump deletion keep only the and */
#include "player.h"

struct Unk03000B90 {
    u8 pad[0x20];
    u32 x20;
};

struct Cfg {
    u8 pad[0x30];
    u16 x30;
    u16 x32;
    u16 x34;
};

extern s8 gUnk_0300010F;
extern u8 gUnk_03000C20;
extern struct Player *gUnk_030019AC;
extern u8 gUnk_03000C1C;
extern u16 gUnk_030009D8;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern struct Cfg gUnk_0885A088;
extern struct Player *gUnk_03000104;
extern struct Unk03000B90 gUnk_03000B90;
extern u32 gUnk_03001A1C;
extern s8 gUnk_03000B80;
extern s8 gUnk_03000BB4;
extern u8 gUnk_03001730[];
extern u8 gUnk_03000E00[];
extern u32 gUnk_08079DA0[];
extern u8 gUnk_03001BA0;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u8 gUnk_03000C24;
extern u8 gUnk_03000C14;
extern u32 gUnk_03000108;
extern s8 gUnk_03000BBC;
extern u8 gUnk_03000DF8;
extern u8 gUnk_03000DD0;
extern u8 gUnk_03001A30[];
extern u8 gUnk_03000B74;
extern u8 gUnk_082EC750[];
extern u8 gUnk_06010000[];

void sub_08034898(u32);
void sub_08032EB8(void *);
void sub_0802BCA4(u32, u32);
struct Player *sub_08006968(void *);
void sub_08029A80(void);
void sub_08030408(u32);
void sub_08029CDC(u16, u16, u16);
u32 sub_08071FE4(void);
void sub_0807204C(u32, u32, u32);
void sub_08038B18(void);
void CpuSet(const void *src, void *dst, u32 control);
void sub_0802F648(void *, u32);
void sub_0802FC24(u32, u32);
void sub_080091A8(u16 *, u16 *);
void sub_08042FB0(u16 *, u16 *);
void sub_08031BF0(u16 *, u16 *);
void sub_0802FCA4(void);
void sub_080149F8(s32);
void sub_08010534(u32, u32, void *);
void sub_08010BE0(u32, u32);
void sub_080300CC(u32);

void sub_0802935C(void)
{
    u16 v;
    u16 *pv;
    u32 mode;
    u32 unused;
    u32 acc;
    volatile u32 *dma;

    gUnk_0300010F = 0;
    if (gPlayer != 0)
        gUnk_03000C20 = *((u8 *)gUnk_030019AC + 0x34);
    else
        gUnk_03000C20 = 6;
    sub_08034898(0);
    gUnk_03000C1C = 0;
    gUnk_030009D8 = 0;
    gUnk_030012A0 = 0;
    gUnk_03001710 = 0;
    sub_08032EB8(&gUnk_0885A088);
    sub_0802BCA4(0, 0);
    gUnk_03000104 = sub_08006968(&gUnk_0885A088);
    pv = &v;
    *pv = 0xA0;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&v;
    dma[1] = 0x07000000;
    dma[2] = 0x81000100;
    dma[2];
    if (gUnk_03000B90.x20 & 3)
        *(volatile u16 *)0x04000000 = 0x1E40;
    else
        *(volatile u16 *)0x04000000 = 0x1E40;
    gUnk_03001A1C = 0;
    if (gUnk_03000B90.x20 & 2) {
        mode = 3;
    } else if (gUnk_03000B90.x20 & 1) {
        mode = 2;
    } else {
        if ((u8)gUnk_03000B80 > 1)
            mode = 1;
        else
            mode = (gUnk_03000BB4 != 0);
    }
    sub_08029A80();
    sub_08030408(mode);
    sub_08029CDC(gUnk_0885A088.x30, gUnk_0885A088.x32, gUnk_0885A088.x34);
    if (sub_08071FE4() != 0xB)
        sub_0807204C(0xB, 0x80, 1);
    sub_08038B18();
    acc = 0;
    v = 0;
    CpuSet(&v, gUnk_03001730, 0x01000008);
    if (gUnk_03000B90.x20 & 1) {
        sub_0802F648(gUnk_03000E00, gUnk_08079DA0[1]);
    } else if (gUnk_03000B90.x20 & 2) {
        sub_0802F648(gUnk_03000E00, gUnk_08079DA0[2]);
    } else if (gUnk_03000BB4 == 0 && gUnk_03000B80 == 0) {
        sub_0802F648(gUnk_03000E00, gUnk_08079DA0[0]);
    } else {
        sub_0802F648(gUnk_03000E00, gUnk_08079DA0[3]);
    }
    if (gUnk_03000B90.x20 & 1) {
        u32 add;
        if (gUnk_03001BA0 <= 5)
            add = gUnk_03001BA0 * 1000;
        else
            add = 0x2710;
        acc += add;
    }
    sub_0802FC24(acc, 1);
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)gUnk_082EC750;
    dma[1] = (u32)gUnk_06010000;
    dma[2] = 0x840000A0;
    dma[2];
    gUnk_0300192C = 0x280;
    gUnk_03001930 = 0x14;
    sub_080091A8(&gUnk_03001930, &gUnk_0300192C);
    sub_08042FB0(&gUnk_03001930, &gUnk_0300192C);
    sub_08031BF0(&gUnk_0300192C, &gUnk_03001930);
    gUnk_03000C24 = 0;
    gUnk_03000C14 = 0;
    sub_08029A80();
    gUnk_03000108 = -1;
    sub_0802FCA4();
    sub_080149F8(gUnk_03000BBC);
    if (gUnk_0300010F != 0)
        sub_08010534(5, gUnk_03000DF8, gUnk_03001A30);
    else
        sub_08010534(gUnk_03000DD0, gUnk_03000DF8, gUnk_03001A30);
    if (gUnk_03000B90.x20 & 2) {
        if ((s8)gUnk_03000DD0 <= 4) {
            sub_08010BE0((u8)(gUnk_03000DD0 + 1), 0);
        } else if ((s8)gUnk_03000B80 == 0) {
            sub_08010BE0(5, 0xE);
        } else if ((s8)gUnk_03000B80 == 1) {
            sub_08010BE0(5, 6);
        }
    } else {
        sub_08010BE0(gUnk_03000DD0, gUnk_03000B74);
    }
    sub_080300CC(1);
}
