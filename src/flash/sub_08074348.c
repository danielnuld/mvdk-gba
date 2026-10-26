#include "global.h"

#define REG_WAITCNT (*(volatile u16 *)0x04000204)

struct FlashType2 {
    u32 romSize;
    u32 sectorSize;
    u8 sectorShift;
    u8 x9;
    u16 sectorCount;
    u16 xC;
    u16 xE;
    u16 wait[2];
    union {
        struct {
            u8 makerId;
            u8 deviceId;
        } separate;
        u16 joined;
    } ids;
};

struct FlashSetup {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    struct FlashType2 type;
};

extern const struct FlashSetup *const gUnk_08077FAC[];
extern u32 gUnk_03001F38;
extern u32 gUnk_03001F44;
extern u32 gUnk_03001F48;
extern u32 gUnk_03001F34;
extern u32 gUnk_03001F4C;
extern const struct FlashType2 *gUnk_03001F3C;

u16 sub_08073E6C(void);

u16 sub_08074348(void)
{
    u16 result;
    u16 flashId;
    const struct FlashSetup *const *setupInfo;

    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;

    flashId = sub_08073E6C();

    setupInfo = gUnk_08077FAC;
    result = 1;

    for (;;) {
        if ((*setupInfo)->type.ids.separate.makerId == 0)
            break;
        if (flashId == (*setupInfo)->type.ids.joined) {
            result = 0;
            break;
        }
        setupInfo++;
    }

    gUnk_03001F38 = (*setupInfo)->f0;
    gUnk_03001F44 = (*setupInfo)->f4;
    gUnk_03001F48 = (*setupInfo)->f8;
    gUnk_03001F34 = (*setupInfo)->fC;
    gUnk_03001F4C = (*setupInfo)->f10;
    gUnk_03001F3C = &(*setupInfo)->type;

    return result;
}
