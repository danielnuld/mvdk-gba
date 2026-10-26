/* NONMATCHING: body matches; only r4/r6 swapped between the pool base and the &cnt pointer (ROM: base r4, cnt ptr r6) */
#include "global.h"

struct Msg {
    u32 a;
    u32 b;
    u32 x08;
    u8 pad_0c[8];
    void *ent;
};

struct Ent {
    s32 n;
    u16 x04;
    u16 x06;
    u8 pad_08[6];
    u8 flag;
    u8 pad_0f[5];
    struct Msg *msg;
};

struct Pool {
    u32 tab[0x22];
    u32 cnt;
    struct Ent *ents;
};

extern struct Pool gUnk_03001E50;
extern u16 gUnk_08669D6C[];

struct Msg *sub_0802BA00(void);

struct Msg *sub_080705B4(u8 a, u8 b, u16 c, u8 d, u8 e)
{
    struct Msg *m;
    struct Ent *ent;
    if (gUnk_03001E50.cnt > 7)
        return 0;
    m = sub_0802BA00();
    if (m == 0)
        return 0;
    ent = &gUnk_03001E50.ents[gUnk_03001E50.cnt];
    gUnk_03001E50.cnt++;
    if (e) {
        if (d == 0x3D) {
            ent->x04 = gUnk_08669D6C[27];
            ent->n = 27;
            ent->flag = 1;
        } else if (d == 0x3E) {
            ent->x04 = gUnk_08669D6C[20];
            ent->n = 20;
            ent->flag = 1;
        } else if (d == 0x3F) {
            ent->x04 = gUnk_08669D6C[13];
            ent->n = 13;
            ent->flag = 1;
        } else if (d == 0x40) {
            ent->x04 = gUnk_08669D6C[6];
            ent->n = 6;
            ent->flag = 0;
        } else if (d == 0x41) {
            ent->x04 = gUnk_08669D6C[0];
            ent->n = 0;
            ent->flag = 0;
        }
    } else {
        if (d == 0x3D) {
            ent->x04 = gUnk_08669D6C[0];
            ent->n = 0;
            ent->flag = 0;
        } else if (d == 0x3E) {
            ent->x04 = gUnk_08669D6C[6];
            ent->n = 6;
            ent->flag = 0;
        } else if (d == 0x3F) {
            ent->x04 = gUnk_08669D6C[13];
            ent->n = 13;
            ent->flag = 0;
        } else if (d == 0x40) {
            ent->x04 = gUnk_08669D6C[20];
            ent->n = 20;
            ent->flag = 1;
        } else if (d == 0x41) {
            ent->x04 = gUnk_08669D6C[27];
            ent->n = 27;
            ent->flag = 1;
        }
    }
    ent->msg = m;
    ent->x06 = c;
    m->a = a;
    m->b = b;
    m->x08 = gUnk_03001E50.tab[ent->n];
    return m;
}
