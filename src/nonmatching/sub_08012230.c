/* NONMATCHING: ROM keeps two separate zero pseudos from entry (r5 for the cancel tail stores, r4 for the confirm args); ours CSEs them into one and puts the sub_08034004 result in r2 instead of r1 */
#include "player.h"

struct Slot {
    u8 pad_00[0x37C];
};

extern u16 gUnk_03001730[];
extern u8 gUnk_0300005C;
extern u8 gUnk_03000058;
extern u8 gUnk_03000059;
extern u8 gUnk_0300005B;
extern struct Slot *gUnk_08078900;
extern u8 gUnk_03000B50;
extern u8 gUnk_03000066[];

u8 sub_08034004(void);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void CpuSet(const void *src, void *dst, u32 control);
void sub_08010DEC(struct Slot *);
void sub_0802A164(void);
u8 sub_080111B4(u8);
void sub_0802F06C(void);
void sub_0802F1D4(void);
void sub_0801168C(u32);

void sub_08012230(void)
{
    u16 k;
    u16 z;
    u8 s;
    u8 c;
    u32 a = 0;
    u32 b = 0;

    gUnk_03001730[1] = 0xFF00;
    gUnk_03001730[3] = 0xFF00;
    c = sub_08034004();
    if (c) {
        c = gUnk_0300005C;
        if (c == 0)
            goto cancel;
        sub_08071990(0x23, 8, 0x10, 0x40, a, 0x80, a);
        s = gUnk_03000058;
        if (s <= 2) {
            u16 zero = 0;
            s16 i;
            s32 off = s * sizeof(struct Slot);

            CpuSet(&zero, (u8 *)gUnk_08078900 + off, 0x010001BE);
            sub_08010DEC((struct Slot *)((u8 *)gUnk_08078900 + off));
            if (gUnk_03000B50 == 1)
                sub_0802A164();
            for (i = 0; i <= 2; i++)
                gUnk_03000066[i] = sub_080111B4(i);
        } else {
            sub_0802F06C();
            sub_0802F1D4();
        }
        gUnk_03000059 = gUnk_03000058;
        gUnk_03000058 = 0;
        gUnk_0300005B = 0;
        sub_0801168C(0);
    } else {
        k = gKeysPressed;
        if (k & 2) {
cancel:
            sub_08071990(0x16, 8, 0x10, 0x40, c, 0x80, c);
            gUnk_03000059 = gUnk_03000058;
            gUnk_03000058 = b;
            gUnk_0300005B = b;
            sub_0801168C(0);
        } else {
            z = k & 0x10;
            if (z) {
                if (gUnk_0300005C == 0) {
                    gUnk_0300005C++;
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            } else if (k & 0x20) {
                if (gUnk_0300005C != 0) {
                    gUnk_0300005C--;
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            }
        }
    }
}
