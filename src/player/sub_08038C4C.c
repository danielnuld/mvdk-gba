#include "global.h"

struct Unk03000B90 {
    u8 pad[0x12];
    s16 x12;
    u8 pad14[0xC];
    u32 x20;
};

extern s32 gUnk_030009C0;
extern s8 gUnk_03000B80;
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_03001930;
extern u8 gUnk_0300192C;

void sub_08042580(void *, void *);
void sub_0804A794(void);
void sub_0805DCC4(void);
void sub_0805B274(void);
void sub_0806225C(void);
void sub_0806360C(void);
void sub_08063A8C(void);
void sub_08067254(void);

void sub_08038C4C(void)
{
    struct Unk03000B90 *p;
    u32 f;
    s32 m;
    s32 x;

    if (gUnk_030009C0 == 5 || gUnk_030009C0 == 2) {
        if (gUnk_03000B90.x20 & 1) {
            sub_08042580(&gUnk_03001930, &gUnk_0300192C);
            sub_0804A794();
        }
    } else {
        p = &gUnk_03000B90;
        f = p->x20;
        if (f & 1) {
            sub_08042580(&gUnk_03001930, &gUnk_0300192C);
            sub_0804A794();
        } else {
            m = gUnk_03000B80;
            if (m == 1) {
                if (!(f & 2)) {
                    sub_08042580(&gUnk_03001930, &gUnk_0300192C);
                } else {
                x = p->x12;
                if (x == 2)
                    sub_0805DCC4();
                else if (x == 1)
                    sub_0805B274();
                else if (x == 4)
                    sub_0806225C();
                else if (x == 5)
                    sub_0806360C();
                }
            } else {
                if (f & 2) {
                    x = p->x12;
                    if (x == 2)
                        sub_0805DCC4();
                    else if (x == 1)
                        sub_0805B274();
                    else if (x == 4)
                        sub_0806225C();
                    else if (x == 5)
                        sub_0806360C();
                } else {
                    if (m == 4)
                        sub_08063A8C();
                    else if (m == 5)
                        sub_08067254();
                }
            }
        }
    }
}
