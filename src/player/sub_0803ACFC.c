#include "player.h"

/* one entry (0x28 bytes) of an object's action list: picked when its check returns true */
struct Action {
    u8 x00;
    u8 x01;
    s16 x02;
    u8 pad_04[0x7];
    u8 x0B;
    u8 pad_0C[0x10];
    u32 x1C;
    u32 x20;
    u8 (*check)(struct Player *, struct Action *);
};

/* p->x84 */
struct ActionList {
    u8 count;
    u8 pad_01[0x23];
    struct Action *actions;
};

extern u32 gUnk_03001958;
extern u32 gUnk_03001A1C;
extern u16 *gUnk_03001A54;
extern u8 gUnk_03001E40[];

void sub_0804AF84(struct Player *);
void sub_0804EFBC(struct Player *);
void sub_0804FE6C(struct Player *);
void sub_08053144(struct Player *);
void sub_080382EC(struct Player *, u32, u32, u32);
void sub_0803E84C(struct Player *, struct Action *, u32);
void sub_08039B64(u32);
void sub_080424F8(void);

void sub_0803ACFC(struct Player *p)
{
    struct Player *owner = &gPlayer[p->x3D];
    struct ActionList *list = (struct ActionList *)p->x84;
    s16 idx = -1;
    s16 anim;
    s16 i;
    struct Action *a;

    if (list->count == 0) {
        if (p->x00 == 7) {
            if ((p->x5C & 0xC00) || (p->x60 & 0x40000))
                sub_0804AF84(p);
            else
                sub_0804EFBC(p);
        } else if (p->x00 == 9) {
            if ((p->x5C & 0xC00) || (p->x60 & 0x40000))
                sub_0804FE6C(p);
            else
                sub_08053144(p);
        }
        return;
    }
    for (i = 0; i < ((struct ActionList *)p->x84)->count; i++) {
        if (list->actions[i].check(p, &list->actions[i])) {
            idx = i;
            anim = list->actions[i].x02;
            break;
        }
    }
    if (i >= ((struct ActionList *)p->x84)->count) {
        idx = ((struct ActionList *)p->x84)->count - 1;
        anim = list->actions[idx].x02;
    }
    if (idx < 0)
        return;
    a = &list->actions[idx];
    sub_080382EC(owner, a->x0B, a->x1C, a->x01);
    if (a->x1C & 0x10)
        sub_0803E84C(p, a, p->x04);
    else
        sub_0803E84C(p, a, anim);
    p->x5C &= 0xFFFFF3FF;
    p->x60 &= 0xBFF0FFFF;
    if (a->x1C & 0x10) {
        u8 id = p->x3D;

        if (id == gUnk_03001958 && (gUnk_03001A1C & 1)) {
            gUnk_03001A1C &= ~7;
            gUnk_03001A54[id] = 0;
        }
        if (p->x00 == 0xBB)
            gUnk_03001E40[p->x48]--;
        sub_08039B64(p->x3D);
    } else {
        if (a->x20 & 0x80)
            sub_080424F8();
        owner->x99 = 1;
    }
}
