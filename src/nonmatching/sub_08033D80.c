/* NONMATCHING: ROM copies the product to a second register before the +255 fixup (r1 = r0); agbcc adds in place */
#include "global.h"

s16 sub_08033D80(s16 a, s16 b)
{
    s32 t = a * b;
    return t / 256;
}
