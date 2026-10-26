#include "global.h"

struct E {
    u8 type;
    u8 v;
    u8 pad[2];
};
extern u32 gUnk_030009C0;
extern u8 gUnk_03000150;
extern struct E gUnk_0807A974[];
extern u8 gUnk_03000B74;
extern s8 gUnk_03000B58;
void sub_0802B470(void);
void sub_0802B518(u16 *a, u16 *b, u16 *c);
void sub_0806E594(u16 *a, u16 *b, u16 *c);
void sub_0800A2B8(u32 a, u32 b, u16 *c, u16 *d, u16 *e);
void sub_0802AF24(u16 *a, u16 *b, u16 *c);
void sub_0802B078(u16 *a, u16 *b, u16 *c);
void sub_0802B1CC(u16 *a, u16 *b, u16 *c);
void sub_0802B31C(u16 *a, u16 *b, u16 *c);
void sub_0802ADAC(s32 d);
void sub_0802AE68(s32 d);

#define ENT (*(k = (s8)gUnk_03000B74 >> 1, m = gUnk_03000B58 * 7, &t[k + m]))

void sub_0802B674(u16 *a, u16 *b, u16 *c)
{
    s32 m, k;
    struct E *t;
    if (gUnk_030009C0 == 0xE) {
        if (gUnk_03000150 != 0) {
            if (gUnk_03000150 != 2)
                sub_0802B470();
            sub_0802B518(a, b, c);
        }
    } else {
        sub_0806E594(a, b, c);
        sub_0800A2B8(8, 0, a, b, c);
        if (gUnk_030009C0 == 0x12 && gUnk_03000150 != 0) {
            t = gUnk_0807A974;
            switch (ENT.type) {
            case 0:
                sub_0802AF24(a, b, c);
                if (gUnk_03000150 != 2)
                    sub_0802ADAC(2);
                break;
            case 1:
                sub_0802B078(a, b, c);
                if (gUnk_03000150 != 2)
                    sub_0802ADAC(-2);
                break;
            case 2:
                sub_0802B1CC(a, b, c);
                if (gUnk_03000150 != 2)
                    sub_0802AE68(2);
                break;
            case 3:
                sub_0802B31C(a, b, c);
                if (gUnk_03000150 != 2)
                    sub_0802AE68(-2);
                break;
            }
        }
    }
}
