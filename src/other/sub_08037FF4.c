#include "global.h"

extern u8 gUnk_030017A0[];

void sub_08037FF4(void)

{
  
  if (*gUnk_030017A0 != '\0') {
    gUnk_030017A0[8] = 1;
  }
  return;
}
