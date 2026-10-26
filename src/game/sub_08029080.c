#include "global.h"

struct B {
    u8 a:3;
    u8 b:2;
    u8 c:1;
    u8 rest:2;
};

extern struct B *gUnk_080788FC;

void sub_08029080(void)
{
    gUnk_080788FC->a = 0;
    gUnk_080788FC->b = 0;
    gUnk_080788FC->c = 1;
}
