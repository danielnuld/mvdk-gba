#include "global.h"

u8 sub_08010068(u8 a, u8 b, u8 c, u8 d, u8 *out);

u8 sub_080111B4(u8 a)
{
    u8 buf[4];
    s16 stage = 0;
    s16 cnt = 0;
    s16 i;
    s16 j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            if (sub_08010068(a, 0, i, j, buf) != 0 && (buf[0] & 0xC0) == 0xC0)
                cnt++;
        }
        if (sub_08010068(a, 0, i, j, buf) != 0 && (buf[0] & 0xC0) == 0xC0)
            cnt++;
        if (sub_08010068(a, 0, i, j + 1, buf) != 0 && (buf[0] & 0xC0) == 0xC0)
            cnt++;
    }
    if (cnt < 0x30)
        return 0;
    stage++;
    cnt = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 7; j++) {
            if (sub_08010068(a, 1, i, j, buf) != 0 && (buf[0] & 0xC0) == 0xC0)
                cnt++;
        }
    }
    if (cnt < 0x2A)
        return stage;
    stage++;
    cnt = 0;
    for (i = 0; i < 6; i++) {
        if (sub_08010068(a, 2, i, 0, buf) != 0)
            cnt++;
        if (sub_08010068(a, 3, i, 0, buf) != 0)
            cnt++;
    }
    if (cnt < 0xC)
        return stage;
    stage++;
    return (u8)stage;
}
