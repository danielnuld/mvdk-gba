#include "global.h"

extern u8 gUnk_03000516[];
extern u8 gUnk_03000512[];
extern u8 gUnk_0300050A[];
extern u8 gUnk_0300050B[];
extern u8 gUnk_0300050C[];
extern u8 gUnk_0300050D[];
extern u8 gUnk_0300050E[];
extern u8 gUnk_03000514[];
extern u8 gUnk_03001D00[];
extern u8 gUnk_03000510[];

void sub_0805DCC4(void)

{
  *(u16 *)gUnk_03000516 = 0;
  *(u16 *)gUnk_03000512 = 0;
  *gUnk_0300050A = 1;
  *gUnk_0300050B = 0;
  *gUnk_0300050C = 0;
  *gUnk_0300050D = 2;
  *gUnk_0300050E = 0;
  *(u16 *)gUnk_03000514 = 0xf0;
  *gUnk_03001D00 = 0;
  *gUnk_03000510 = 0;
  return;
}
