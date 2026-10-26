/* NONMATCHING: the table select before memcpy (gUnk_0807638C / gUnk_080763AC by gUnk_0300005D): ROM keeps two separate ldr+b arms, ours hoists one literal load above the cmp; the rest follows */
#include "player.h"

struct Slot {
    u8 pad_00[8];
    u8 x08;
    u8 pad_09[0x13 - 9];
    u8 x13;
    u8 pad_14[0x313 - 0x14];
    u8 x313;
    u8 pad_314[0x37C - 0x314];
};

extern u16 gUnk_03001730[];
extern u8 gUnk_03000058;
extern u8 gUnk_03000059;
extern u8 gUnk_0300005B;
extern u8 gUnk_0300005C;
extern u8 gUnk_0300005D;
extern struct Slot *gUnk_08078900;
extern u8 gUnk_080A8668;
extern s32 *gUnk_0807CA94;
extern const u8 gUnk_0807638C[];
extern const u8 gUnk_080763AC[];

void *memcpy(void *, const void *, u32);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_0801168C(u32);
u8 sub_08034004(void);

static inline u8 chk(u8 i)
{
    struct Slot *s = &gUnk_08078900[i];

    if (i != 3 && (s->x313 & 0x80) && s->x08 >= gUnk_080A8668)
        return 1;
    return 0;
}

static inline u8 chk13(u8 i)
{
    struct Slot *s = &gUnk_08078900[i];

    if (s->x13 & 0x80)
        return 1;
    return 0;
}

void sub_08011F60(void)
{
    s8 buf[0x20];
    u8 c;
    u16 a;
    u16 b;
    s32 r;

    gUnk_03001730[3] = 0xFF00;
    c = sub_08034004();
    if (c) {
        if (gUnk_03000058 <= 2)
            r = chk13(gUnk_03000058);
        else
            r = *gUnk_0807CA94;
        if (r == 0) {
            sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            return;
        }
        sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_0300005B = 3;
        gUnk_0300005C = 0;
        return;
    }
    a = gKeysPressed & 2;
    if (a) {
        sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03000059 = gUnk_03000058;
        gUnk_03000058 = 0;
        gUnk_0300005B = 0;
        sub_0801168C(0);
        return;
    }
    if (gKeysPressed & 0xC0)
        sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
    b = gKeysPressed & 0x10;
    if (b) {
        gUnk_03000059 = gUnk_03000058;
        sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        if (gUnk_03000058 < gUnk_0300005D + 2)
            gUnk_03000058++;
        else
            gUnk_03000058 = 0;
        if (gUnk_0300005D != 0)
            memcpy(buf, gUnk_0807638C, 0x20);
        else
            memcpy(buf, gUnk_080763AC, 0x20);
        gUnk_03001730[4] = -buf[gUnk_03000058];
        r = chk(gUnk_03000058);
        if (r != 0)
            gUnk_03001730[5] = 0xFF00;
        else
            gUnk_03001730[5] = 0;
    } else if (gKeysPressed & 0x20) {
        gUnk_03000059 = gUnk_03000058;
        sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        if (gUnk_03000058 != 0)
            gUnk_03000058--;
        else
            gUnk_03000058 = gUnk_0300005D + 2;
        if (gUnk_0300005D != 0)
            memcpy(buf, gUnk_0807638C, 0x20);
        else
            memcpy(buf, gUnk_080763AC, 0x20);
        gUnk_03001730[4] = -buf[gUnk_03000058];
        r = chk(gUnk_03000058);
        if (r != 0)
            gUnk_03001730[5] = 0xFF00;
        else
            gUnk_03001730[5] = 0;
    }
}
