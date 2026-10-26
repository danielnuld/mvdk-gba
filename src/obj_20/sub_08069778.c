#include "obj20.h"

extern struct Player *gUnk_030019AC;

void sub_08069778(struct Player *o)
{
    if (o->x00 == 0x87) {
        if (gUnk_0866587C[gUnk_030006E4->x1B2]) {
            if (o->x54 == 0x12C || gUnk_030019AC->x04 == 0x19A || gUnk_030019AC->x04 == 0x19D) {
                sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
                OBJ20_CALL(0x2A, x1AC);
            }
        } else if (gUnk_030006E4->x0C->x04 == 0x2A) {
            sub_08071990(0xAB, 8, 0x10, 0x40, 0, 0x80, 0);
            OBJ20_CALL(0x27, x1AC);
        }
    } else {
        if (!gUnk_0866587C[gUnk_030006E4->x1B2]) {
            if (o->x54 == 0x12C || gUnk_030019AC->x04 == 0x19A || gUnk_030019AC->x04 == 0x19D) {
                sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
                OBJ20_CALL(0x2A, x1AD);
            }
        } else if (gUnk_030006E4->x08->x04 == 0x2A) {
            sub_08071990(0xAB, 8, 0x10, 0x40, 0, 0x80, 0);
            OBJ20_CALL(0x27, x1AD);
        }
    }
}
