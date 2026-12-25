#include "ssp_units.h"
#include <float.h>
static int finite_d(double v) {return v>=-DBL_MAX&&v<=DBL_MAX;}
int ssp_accel_g(const ssp_calibration* c,const int16_t raw[3],float out[3]) {
 if(!c||!raw||!out||c->verified!=1)return 0;
 double v[3];unsigned used=0;
 for(unsigned i=0;i<3;i++){unsigned a=c->axis[i];
  if(a>=3||(used&(1u<<a))||(c->sign[i]!=1&&c->sign[i]!=-1)||
     !(c->accel_mps2_per_lsb[a]>0)||!finite_d(c->accel_mps2_per_lsb[a])||
     !finite_d(c->accel_offset_mps2[a]))return 0;
  used|=1u<<a;v[i]=c->sign[i]*(raw[a]*c->accel_mps2_per_lsb[a]+c->accel_offset_mps2[a])/9.80665;
  if(!(v[i]>=-FLT_MAX&&v[i]<=FLT_MAX))return 0;
 }
 for(unsigned i=0;i<3;i++)out[i]=(float)v[i];return 1;
}
int ssp_pressure_bar(const ssp_calibration* c,int32_t raw,float* out) {
 if(!c||!out||c->verified!=1||!(c->pressure_pa_per_lsb>0)||
    !finite_d(c->pressure_pa_per_lsb)||!finite_d(c->pressure_offset_pa))return 0;
 double x=(raw*c->pressure_pa_per_lsb+c->pressure_offset_pa)/100000.0;
 if(!(x>0&&x<=FLT_MAX))return 0;*out=(float)x;return 1;
}
