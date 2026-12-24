#define main board
#include "lab3.c"
#undef main
int main(void){
bmpT1=27504;bmpT2=26435;bmpT3=-1000;assert(BmpCompensateT(519888)==2508);
ScanBus();assert(strstr(out,"Found: 4"));
ReadIds();assert(ids[0] && ids[1] && ids[2]);
LsmInit();LisInit();BmpInit();assert(lsmReady && lisReady && bmpReady);
LsmPrint();LisPrint();BmpPrint();
assert(lsmBurst==1 && lisBurst==1 && bmpBurst==1);
assert(strstr(out,"25.08") && strstr(out,"26.00"));
VariantTask();puts(out);assert(reads==192);assert(strstr(out,"span 63 LSB (3.84 mg)"));
statusValue=12;assert(MeasureZ(0x10,"12.5")==I2C_RES_NACK);
statusValue=0;assert(MeasureZ(0x10,"12.5")==I2C_RES_TIMEOUT);
statusValue=4;assert(MeasureZ(0x10,"12.5")==I2C_RES_BUS);
puts("192 readings, BMP compensation=2508; NACK/BUS/TIMEOUT handled");
statusValue=3;readyFlag=0;polls=0;
assert(MeasureZ(0x10,"12.5")==I2C_RES_TIMEOUT && polls==400);
puts("XLDA=0: TIMEOUT after 400 polls");
out[0]=0;lsmId=0x69;
assert(!ReadOneId("LSM WHO_AM_I",0x6a,0x0f,0x6a));
lsmId=0x6a;assert(ReadOneId("LSM WHO_AM_I",0x6a,0x0f,0x6a));
puts(out);
probeFault=2;assert(I2cProbe(0x6a)==I2C_RES_TIMEOUT);
probeFault=3;assert(I2cProbe(0x6a)==I2C_RES_BUS);
probeFault=0;assert(I2cProbe(0x6b)==I2C_RES_NACK);
readyFlag=1;profile=1;out[0]=0;
puts("Negative Z / synthetic amplitudes 4, 12, 32");
VariantTask();puts(out);
assert(reads==384 && strstr(out,"-999.42 mg"));
assert(strstr(out,"span 8 LSB") && strstr(out,"span 24 LSB") && strstr(out,"span 64 LSB"));
puts("PASS 3");return 0;}