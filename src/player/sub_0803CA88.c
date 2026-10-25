#include "global.h"

struct SortEntry {
    u16 a;
    u16 key;
    u16 c;
    u16 d;
};

void sub_0803CA88(struct SortEntry *arr, s16 n)
{
    s16 i, j;
    struct SortEntry t;

    if (n > 1) {
        for (i = n - 1; i >= 0; i--) {
            for (j = 1; j <= i; j++) {
                if (arr[j - 1].key > arr[j].key) {
                    t.key = arr[j].key;
                    t.a = arr[j].a;
                    t.c = arr[j].c;
                    arr[j].key = arr[j - 1].key;
                    arr[j].a = arr[j - 1].a;
                    arr[j].c = arr[j - 1].c;
                    arr[j - 1].key = t.key;
                    arr[j - 1].a = t.a;
                    arr[j - 1].c = t.c;
                }
            }
        }
    }
}
