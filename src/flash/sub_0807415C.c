/* NONMATCHING: matches byte-for-byte with CFLAGS -O1 (the SDK flash library is built -O1, Makefile uses -O2): build src/flash/ with -O1 and move it there */
#include "../lib2/flash.h"

u8 *sub_0807415C(u8 *src, u8 *tgt, u32 size)
{
    while (size-- != 0) {
        if (*tgt++ != *src++)
            return tgt - 1;
    }
    return 0;
}
