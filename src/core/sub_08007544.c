#include "global.h"

struct S90 {
    u8 pad[0x14];
    s32 x14;
    s32 x18;
    u8 x1c;
    u8 x1d;
    u8 pad2[2];
    u32 x20;
};

extern s32 gUnk_03000B54;
extern u8 gUnk_030009E8;
extern u8 gUnk_03000B5C;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A38;
extern struct S90 gUnk_03000B90;
extern u8 *gUnk_03001C78;
extern u8 gUnk_03000033;
extern u16 gUnk_03001748;
extern u32 gUnk_030019A0;
struct S1B30 {
    u8 pad[0x14];
    u32 x14;
};
extern struct S1B30 gUnk_03001B30;
extern u8 gUnk_03000029;
extern s32 gUnk_030009C0;
extern u32 gUnk_03000038;
extern u16 gUnk_030009D8;
extern s8 gUnk_03000BBC;
extern s8 gUnk_03000B80;
extern u32 gUnk_0300003C;
extern u32 gUnk_03000034;
extern s32 gUnk_0300002C;

void sub_08071CD4();
void sub_080720AC();
void sub_0807204C();
void sub_08071990();
s32 sub_08072144();
void sub_08014A58();
void sub_080070E8();
void sub_08071FA0();
s32 sub_08072038();
void sub_08006D44();

void sub_08007544(void)
{
    u32 r7 = 0;
    s32 *pb = &gUnk_03000B54;
    s32 t = *pb;

    if (t > 0x708)
        r7 = 1;
    if (t > 0 && gUnk_030009E8 != 0 && gUnk_03000B5C == 0) {
        if ((gUnk_03001A1C & 0x00901000) == 0 && gUnk_03001A38 == 0) {
            if ((gUnk_03000B90.x20 & 2) != 0 && *(s8 *)(gUnk_03001C78 + 0x34) == 0) {
                if (gUnk_03000033 == 0) {
                    sub_08071CD4();
                    gUnk_03000033 = 1;
                    gUnk_030009E8 = 0;
                }
            } else {
                *pb = t - gUnk_03001748;
            }
        }
        if (gUnk_03000B54 <= 0 && (gUnk_030019A0 & 0x80000000) == 0) {
            gUnk_03001B30.x14 |= 0x20;
            gUnk_03000B54 = 0;
            gUnk_03001A1C |= 0x400;
            gUnk_03000029 = 0;
            if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2) {
                sub_080720AC();
                sub_0807204C(0x3f, 0x80, 0);
            }
        }
    }
    if (gUnk_03000038 & 0x2000000)
        sub_08071990(0x44, 8, 0x10, 0x40, 0, 0x80, 0);
    if (r7 != 0 && gUnk_03000B54 <= 0x708 && (gUnk_03001A1C & 0x80) == 0) {
        gUnk_03000029 = 0;
        if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2) {
            sub_080720AC();
            sub_0807204C(6, 0x80, 0);
        }
    }
    if (gUnk_03000038 & 0x8000) {
        gUnk_03000029 = 0;
        if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2) {
            sub_080720AC();
            sub_08071CD4();
        }
        gUnk_030009E8 = 0;
    }
    if (gUnk_03000038 & 0x800)
        sub_08071CD4();
    if ((gUnk_03001A1C & 0x800) && sub_08072144() != 0) {
        gUnk_030009D8++;
        if (gUnk_03000BBC > 1) {
            *(volatile s32 *)&gUnk_03000B54;
            sub_08014A58(-1);
            sub_080070E8(0xe, 0);
        } else {
            sub_08014A58(-1);
            sub_080070E8(0x14, 1);
        }
    }
    if (gUnk_03000038 & 0x80) {
        if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2) {
            sub_080720AC();
            sub_0807204C(3, 0x80, 0);
        }
    } else if ((gUnk_03001A1C & 0x80) && sub_08072144() != 0) {
        sub_080070E8(0xd, 1);
    }
    if (gUnk_03000038 & 0x2000) {
        s32 st = gUnk_030009C0;
        u8 v;
        u8 *p;
        if (st == 5 || st == 2) {
            p = &gUnk_03000029;
            v = 1;
        } else if ((gUnk_03000B90.x20 & 2) != 0) {
            p = &gUnk_03000029;
            v = 0;
        } else {
            if (st != 5 && st != 2 && gUnk_03000B80 != 5) {
                sub_080720AC();
                sub_08071FA0(gUnk_03000B90.x14, gUnk_03000B90.x18, 1, &gUnk_03000B90.x1d);
            }
            p = &gUnk_03000029;
            v = 1;
        }
        *p = v;
        gUnk_030009E8 = 1;
    }
    if (gUnk_03000B5C == 0 && (gUnk_03000B90.x20 & 2) && gUnk_03000029 == 0 && gUnk_030009E8 != 0
        && sub_08072144() != 0) {
        if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2)
            sub_08071FA0(gUnk_03000B90.x14, gUnk_03000B90.x18, 1, &gUnk_03000B90.x1d);
        gUnk_03000029 = 1;
    }
    if (gUnk_03000038 & 0x10000) {
        gUnk_030009E8 = 0;
        gUnk_03000029 = 0;
        if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2) {
            sub_08071CD4();
            sub_080720AC();
            sub_0807204C(3, 0x80, 0);
        }
        gUnk_03000B5C = 1;
    }
    if (gUnk_03000038 & 0x20000) {
        gUnk_030009E8 = 0;
        gUnk_03000029 = 0;
        if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2 && gUnk_03000B5C == 0) {
            sub_08071CD4();
            sub_080720AC();
            sub_0807204C(4, 0x80, 0);
        }
        gUnk_03000B5C = 1;
    }
    if (gUnk_03000038 & 0x40000) {
        gUnk_030009E8 = 0;
        gUnk_03000029 = 0;
        if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2 && gUnk_03000B5C == 0) {
            sub_08071CD4();
            sub_080720AC();
            sub_0807204C(5, 0x80, 0);
        }
        gUnk_03000B5C = 1;
    }
    if (gUnk_03000038 & 0x100) {
        gUnk_03000029 = 0;
        gUnk_030009E8 = 0;
        if (gUnk_03000B80 != 5)
            sub_08071CD4();
        if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2) {
            u32 f = gUnk_03000B90.x20;
            if ((f & 2) == 0) {
                if ((f & 8) != 0) {
                    sub_080720AC();
                    sub_0807204C(0x15, 0x80, 0);
                } else if (gUnk_03000B80 == 5) {
                    sub_080720AC();
                    sub_0807204C(0x41, 0x80, 0);
                } else if ((f & 1) == 0) {
                    sub_080720AC();
                    sub_0807204C(2, 0x80, 0);
                }
            }
        }
        gUnk_03000B5C = 1;
    }
    if (gUnk_03000B5C == 0) {
        if (gUnk_03000B54 > 0x708) {
            if (gUnk_03000038 & 0x4000000) {
                if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2) {
                    sub_080720AC();
                    sub_0807204C(0xe, 0x80, 1);
                }
            } else if (gUnk_0300003C & 0x4000000) {
                if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2) {
                    sub_080720AC();
                    sub_08071FA0(gUnk_03000B90.x14, gUnk_03000B90.x18, 1, &gUnk_03000B90.x1d);
                }
            }
        }
        if (gUnk_03000B5C == 0 && gUnk_03000B54 > 0x708) {
            if ((gUnk_03000038 & 1) != 0
                || ((gUnk_03001A1C & 1) != 0 && (gUnk_03000034 & 4) != 0 && (gUnk_03001A1C & 4) == 0)) {
                sub_080720AC();
                sub_0807204C(1, 0x80, 1);
            }
            if ((gUnk_03000038 & 4) != 0 || ((gUnk_03000034 & 1) != 0 && (gUnk_03001A1C & 1) == 0)) {
                if (sub_08072038() != gUnk_03000B90.x14) {
                    sub_080720AC();
                    sub_08071FA0(gUnk_03000B90.x14, gUnk_03000B90.x18, 1, &gUnk_03000B90.x1d);
                }
            }
        }
    }
    if (gUnk_03000038 & 0x4000) {
        u32 f = gUnk_03000B90.x20;
        if ((f & 2) != 0) {
            gUnk_0300002C = 0x1e;
        } else if ((f & 8) != 0) {
            gUnk_0300002C = 0xf0;
        } else if ((f & 1) != 0) {
            gUnk_0300002C = 0x1e;
        } else if (gUnk_03000B80 == 5) {
            gUnk_0300002C = 0x10D;
        } else {
            gUnk_0300002C = 0x96;
        }
    }
    sub_08006D44();
}
