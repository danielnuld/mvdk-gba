/* NONMATCHING: save-slot load and x04 |= 1 rewritten as inlines (loadSlot, setFlag): 12 diff lines left. Inline param order
 * (i, p58, p80, p74) gives the ROM registers (B74 in ip, B80 in r4) but loads B80 before B74 (ROM: B58, B74, B80);
 * order (i, p58, p74, p80) gives the load order but swaps r3/r4 (B80 vs the gUnk_08078900 base). The x00 index sum
 * is (plus off base) in ours, ROM (plus base off) tied to the base (adds r3, r3, r0).
 * Round 7: with order (i, p58, p74, p80), `do { t = gUnk_08078900[...].x00; } while (0)` puts the base in r3 (local-alloc tie broken by priority) but then *gUnk_080788F4 swaps with p80 (18 lines); also wrapping `if (*p80 == 0)` as a do-while read gets p80 into r4 (14) but reloads *p80. Integer-base / (T *)(off + (u32)base) forms for the x00 sum: no change (the sum is CSE'd). */
#include "player.h"

struct Slot {
    s8 x00;
    u8 pad_01;
    u8 x02;
    u8 x03;
    u32 x04;
    u8 x08;
    u8 pad_09[0x13 - 9];
    u8 x13;
    u8 pad_14[0x313 - 0x14];
    u8 x313;
    u8 pad_314[0x37C - 0x314];
};

extern u8 gUnk_03000058;
extern u8 gUnk_03000059;
extern u8 gUnk_0300005B;
extern u8 gUnk_0300005D;
extern u8 gUnk_03000B50;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;
extern u8 gUnk_03000B80;
extern s8 gUnk_03000BBC;
extern struct Slot *gUnk_08078900;
extern u8 gUnk_080A8668;
extern u8 *gUnk_080788F4;
extern u32 *gUnk_0807CA94;

void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_080070E8(u32, u32);
u8 sub_08034004(void);
void sub_0801168C(u32);
u8 sub_0800FE2C(u32, u32, u32, u8 *);
void sub_0802D468(u32, u32, u32, u32);
void sub_0802A164(void);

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

    if (i <= 2 && (s->x13 & 0x80))
        return 1;
    return 0;
}

static inline s8 findSlot(void)
{
    s32 i;

    for (i = 0; i <= 2; i++) {
        if (chk13(i))
            return i + 1;
    }
    return 0;
}

static inline void loadSlot(u8 i, u8 *p58, u8 *p80, u8 *p74)
{
    struct Slot *s = &gUnk_08078900[i];
    u8 v = s->x02 & 0xF;
    *p80 = s->x03;
    *p74 = v;
    *p58 = (s->x02 >> 4) & 7;
    *p80 = s->x03;
    {
        s32 t = gUnk_08078900[*gUnk_080788F4].x00;
        gUnk_03000BBC = t;
    }
    if (*p80 == 0)
        *p74 = v * 2;
}

static inline void setFlag(u32 f)
{
    struct Slot *s = &gUnk_08078900[*gUnk_080788F4];
    s->x04 |= f;
}

void sub_08011768(void)
{
    u8 buf[4];
    u8 c;
    u16 a;
    s8 n;
    u8 v;
    struct Slot *s;

    c = sub_08034004();
    if (c) {
        if (gUnk_03000058 == 5) {
            n = findSlot();
            if (*gUnk_0807CA94 == 0 && n == 0) {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
                return;
            }
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_03000059 = gUnk_03000058;
            if (n > 0)
                gUnk_03000058 = n - 1;
            else
                gUnk_03000058 = 0;
            gUnk_0300005B = 2;
            sub_0801168C(1);
            return;
        } else if (gUnk_03000058 == 4) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(4, 1);
            return;
        } else if (gUnk_03000058 == 3) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x1D, 1);
            return;
        } else if (gUnk_03000058 <= 2) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            *gUnk_080788F4 = gUnk_03000058;
            loadSlot(*gUnk_080788F4, &gUnk_03000B58, &gUnk_03000B80, &gUnk_03000B74);
            if (sub_0800FE2C(0, 0, 0, buf)) {
                sub_080070E8(8, 1);
                return;
            }
            sub_0802D468(3, 0x29, 8, 1);
            sub_080070E8(0x1E, 1);
            setFlag(1);
            if (gUnk_03000B50 == 1)
                sub_0802A164();
            return;
        }
    } else if (gKeysPressed & 2) {
        sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
        sub_080070E8(7, 1);
        return;
    }

    if (gUnk_03000058 <= 7) {
        if (gUnk_03000058 <= 3) {
            if (gKeysPressed & 0x10) {
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                gUnk_03000059 = gUnk_03000058;
                if (gUnk_03000059 == 2 && gUnk_0300005D == 0)
                    gUnk_03000058 = gUnk_03000059 + 1;
                gUnk_03000058++;
            } else if (gUnk_03000058 <= 2 && (gKeysPressed & 0x80)) {
                if (chk(gUnk_03000058)) {
                    sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
                    gUnk_03000059 = gUnk_03000058;
                    gUnk_03000058 += 6;
                    gUnk_0300005B = 1;
                    return;
                }
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            if (gKeysPressed & 0x80) {
                if (gUnk_03000058 == 4) {
                    sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
                    gUnk_03000059 = gUnk_03000058;
                    gUnk_03000058++;
                } else {
                    sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            }
            if (gKeysPressed & 0x10) {
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                gUnk_03000059 = gUnk_03000058;
                gUnk_03000058 = 0;
            }
        }
    } else if (gKeysPressed & 0x10) {
        sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03000059 = gUnk_03000058;
        gUnk_03000058 = 0;
    }

    if (gUnk_03000058 != 0) {
        if (gUnk_03000058 <= 4) {
            if (gKeysPressed & 0x20) {
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                gUnk_03000059 = gUnk_03000058;
                if (gUnk_03000059 == 4 && gUnk_0300005D == 0)
                    gUnk_03000058 = gUnk_03000059 - 1;
                gUnk_03000058--;
            }
            if (gKeysPressed & 0x40)
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
        } else {
            a = gKeysPressed & 0x40;
            if (a) {
                sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
                gUnk_03000059 = gUnk_03000058;
                gUnk_03000058--;
            } else if (gKeysPressed & 0x20) {
                sub_08071990(0x17, 8, 0x10, 0x40, a, 0x80, a);
                gUnk_03000059 = gUnk_03000058;
                if (gUnk_0300005D == 0)
                    gUnk_03000058 = gUnk_03000059 - 1;
                gUnk_03000058 -= 2;
            }
        }
    } else {
        if (gKeysPressed & 0x40)
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            if (gKeysPressed & 0x20) {
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                gUnk_03000059 = gUnk_03000058;
                gUnk_03000058 = 4;
            }
    }
}
