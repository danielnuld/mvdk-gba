/* NONMATCHING: registers only - '(REG_WAITCNT & ~3)' puts the mask in r0 and the value in r1 (ROM: value r0, mask r1) */
#include "flash.h"

extern u32 gUnk_08077FAC[];
extern u32 gUnk_03001F44;
extern u32 gUnk_03001F48;
extern u32 gUnk_03001F34;
extern u32 gUnk_03001F4C;
extern u32 gUnk_03001F38;

u16 sub_08073E6C(void);

u32 sub_08074348(void)
{
    u16 id;
    u32 r;
    u32 *p;

    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;
    id = sub_08073E6C();
    p = gUnk_08077FAC;
    r = 1;
    for (; ((struct FlashSetup *)*p)->type.ids.separate.makerId != 0; p++) {
        if (id == ((struct FlashSetup *)*p)->type.ids.joined) {
            r = 0;
            break;
        }
    }
    gUnk_03001F44 = ((struct FlashSetup *)*p)->f0;
    gUnk_03001F48 = ((struct FlashSetup *)*p)->f4;
    gUnk_03001F34 = ((struct FlashSetup *)*p)->f8;
    gUnk_03001F4C = ((struct FlashSetup *)*p)->fC;
    gUnk_03001F38 = ((struct FlashSetup *)*p)->f10;
    gUnk_03001F3C = &((struct FlashSetup *)*p)->type;
    return r;
}
