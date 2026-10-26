#include "global.h"

void sub_0802FB18(u8 *buf, u32 n)
{
    u8 i;

    for (i = 0; i <= 5; i++) buf[i] = 0;
    i = 0;
    if (n != 0) {
        do {
            buf[i] = n % 10;
            n /= 10;
            i++;
        } while (i <= 5 && n != 0);
    }
}
