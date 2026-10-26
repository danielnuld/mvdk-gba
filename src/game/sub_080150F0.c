#include "global.h"

struct Arg {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
};

extern s8 gUnk_03000BD4;
extern u32 gUnk_0807951C[];
extern u32 gUnk_080794EC[];
extern u32 gUnk_08079534[];
extern u32 gUnk_08079504[];
extern u32 gUnk_087B8A08;
extern u32 gUnk_087C81C8;
extern u32 gUnk_087D9894;
extern u32 gUnk_087CB20C;
extern u32 gUnk_03000070;
extern u8 gUnk_03000083;
void sub_08032F24(struct Arg *s, s32 v);
void sub_08032788(u32 a, u32 b);
u32 sub_08006968(u32 a);
void sub_08029D80(void);

void sub_080150F0(u8 which)
{
    struct Arg s;
    switch (which) {
    case 0:
        s.a = 0;
        s.b = 0;
        s.c = 0;
        s.d = gUnk_0807951C[gUnk_03000BD4];
        sub_08032F24(&s, -1);
        sub_08032788(gUnk_080794EC[gUnk_03000BD4], 3);
        gUnk_03000070 = sub_08006968((u32)&gUnk_087B8A08);
        break;
    case 1:
        s.a = 0;
        s.b = 0;
        s.c = 0;
        s.d = gUnk_08079534[gUnk_03000BD4 - 1];
        sub_08032F24(&s, -1);
        sub_08032788(gUnk_08079504[gUnk_03000BD4 - 1], 3);
        gUnk_03000070 = sub_08006968((u32)&gUnk_087CB20C);
        break;
    case 2:
        s.a = 0;
        s.b = 0;
        s.c = 0;
        s.d = (u32)&gUnk_087C81C8;
        sub_08032F24(&s, -1);
        sub_08032788(0x11, 3);
        gUnk_03000070 = sub_08006968((u32)&gUnk_087B8A08);
        break;
    case 3:
        s.a = 0;
        s.b = 0;
        s.c = 0;
        s.d = (u32)&gUnk_087D9894;
        sub_08032F24(&s, -1);
        sub_08032788(0x18, 3);
        gUnk_03000070 = sub_08006968((u32)&gUnk_087CB20C);
        break;
    case 4:
        gUnk_03000083 = 7;
        sub_08029D80();
        break;
    case 5:
        gUnk_03000083 = 9;
        sub_08029D80();
        break;
    }
}
