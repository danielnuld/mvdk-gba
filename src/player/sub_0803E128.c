#include "player.h"

struct AnimFrame {
    u32 x00;
    u32 x04;
    struct OamData *oam;
    u32 x0C;
    u32 x10;
    u32 x14;
};

struct Anim {
    struct AnimFrame *frames;
    u16 x04;
    u8 palette;
    u8 x07;
    u16 x08;
    u16 count;
};

struct Anim *sub_08038D1C(u8 type);
void sub_0803DD20(struct Player *obj, struct AnimFrame *frame, u32 arg);

void sub_0803E128(s16 index, u16 frameNum)
{
    struct Player *obj = &gPlayer[index];
    struct Anim *anim = sub_08038D1C(obj->x00);
    s16 f;
    struct AnimFrame *frame;

    if (index > 19)
        return;
    f = frameNum;
    if (anim->count <= f)
        return;
    frame = &anim->frames[f];
    obj->x04 = frameNum;
    obj->oam = *frame->oam;
    obj->oam.paletteNum = anim->palette;
    obj->oam.x = obj->x >> 8;
    obj->oam.y = obj->y >> 8;
    obj->x88 = frame->x04;
    obj->x94 = frame->x0C;
    obj->x8C = (u32)frame->oam;
    obj->x84 = frame->x00;
    obj->x5C = 0;
    obj->x02 = 0;
    obj->x60 = 0;
    sub_0803DD20(obj, frame, 0);
}
