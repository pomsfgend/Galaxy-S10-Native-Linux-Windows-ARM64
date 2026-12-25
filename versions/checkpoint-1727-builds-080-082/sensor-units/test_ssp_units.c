#include "ssp_units.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void){
 ssp_calibration c={0};int16_t r[]={100,-200,0};float g[]={9,9,9},p=9;
 assert(!ssp_accel_g(&c,r,g)&&g[0]==9);assert(!ssp_pressure_bar(&c,101325,&p)&&p==9);
 c.verified=1;c.axis[0]=1;c.axis[1]=0;c.axis[2]=2;c.sign[0]=-1;c.sign[1]=1;c.sign[2]=1;
 for(int i=0;i<3;i++)c.accel_mps2_per_lsb[i]=9.80665/100;
 assert(ssp_accel_g(&c,r,g)&&fabs(g[0]-2)<1e-6&&fabs(g[1]-1)<1e-6&&g[2]==0);
 c.pressure_pa_per_lsb=1;assert(ssp_pressure_bar(&c,101325,&p)&&fabs(p-1.01325)<1e-6);
 c.axis[2]=0;assert(!ssp_accel_g(&c,r,g));c.axis[2]=2;c.sign[2]=0;assert(!ssp_accel_g(&c,r,g));
 c.sign[2]=1;c.accel_mps2_per_lsb[2]=NAN;assert(!ssp_accel_g(&c,r,g));
 c.pressure_pa_per_lsb=INFINITY;assert(!ssp_pressure_bar(&c,101325,&p));
 c.pressure_pa_per_lsb=1;assert(!ssp_pressure_bar(&c,-1,&p));assert(!ssp_pressure_bar(&c,0,&p));
 puts("SSP_UNITS_PASS verified guard, axis permutation, sign, 1g, 101325Pa, invalid pressure, NaN and infinity");
}
