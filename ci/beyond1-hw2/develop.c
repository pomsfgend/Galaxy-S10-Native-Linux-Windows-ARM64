/* SPDX-License-Identifier: MIT
 * Diagnostic Bayer10 (V4L2 BA10/RG10/GB10/BG10 expanded LE) to full-size RGB.
 * No acquisition, AE, DNG calibration, lens correction or ISP claims.
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static const char *grid;
static unsigned W,H;
static uint16_t *raw;
static unsigned at(int x,int y) { return raw[(unsigned)y*W+(unsigned)x]; }
static char color(int x,int y){return grid[2*(y&1)+(x&1)];}
static unsigned char pixel(int x,int y,char c,unsigned black) {
 unsigned sum=0,n=0;
 if(color(x,y)==c){sum=at(x,y);n=1;}
 else for(int j=y-1;j<=y+1;j++)for(int i=x-1;i<=x+1;i++){
  if(i>=0&&j>=0&&(unsigned)i<W&&(unsigned)j<H&&color(i,j)==c){sum+=at(i,j);++n;}
 }
 unsigned v=(sum+n/2)/n;
 return v<=black?0:(unsigned char)(((v-black)*255U+(1023U-black)/2)/(1023U-black));
}
static int dim(const char *s,unsigned *out){
 char *tail=NULL;
 if(!*s||strspn(s,"0123456789")!=strlen(s))return 0;
 unsigned long v=strtoul(s,&tail,10);
 if(*tail||v>32768)return 0;
 *out=(unsigned)v;return 1;
}
int main(int argc,char **argv){
 if(argc!=8){fprintf(stderr,"develop BA10 width height stride_bytes black input.raw new.ppm\n");return 2;}
 unsigned stride=0,black=0;
 if(!dim(argv[2],&W)||!dim(argv[3],&H)||!dim(argv[4],&stride)||!dim(argv[5],&black))return 2;
 if(W<2||H<2||W>8192||H>8192||(W&1)||(H&1)||(stride&1)||stride<W*2||black>1022)return 2;
 grid=!strcmp(argv[1],"BA10")?"GRBG":!strcmp(argv[1],"RG10")?"RGGB":
      !strcmp(argv[1],"GB10")?"GBRG":!strcmp(argv[1],"BG10")?"BGGR":NULL;
 if(!grid)return 2;
 FILE *f=fopen(argv[6],"rb");if(!f)return 3;
 raw=malloc(sizeof(*raw)*W*H);unsigned char *row=malloc(stride+3*W);
 if(!raw||!row)return 4;
 uint64_t sums[3]={0};unsigned lo=1023,hi=0;
 for(unsigned y=0;y<H;y++){
  if(fread(row,1,stride,f)!=stride)return 5;
  for(unsigned x=0;x<W;x++){
   unsigned v=row[2*x]+256U*row[2*x+1];if(v>1023)return 6;
   raw[y*W+x]=(uint16_t)v;if(v<lo)lo=v;if(v>hi)hi=v;
  }
 }
 if(fgetc(f)!=EOF||ferror(f)||fclose(f))return 7;
 FILE *o=fopen(argv[7],"wbx");if(!o)return 8;
 if(fprintf(o,"P6\n%u %u\n255\n",W,H)<0)return 9;
 for(unsigned y=0;y<H;y++){
  for(unsigned x=0;x<W;x++)for(unsigned c=0;c<3;c++){
   row[3*x+c]=pixel((int)x,(int)y,"RGB"[c],black);sums[c]+=row[3*x+c];
  }
  if(fwrite(row,3,W,o)!=W)return 9;
 }
 if(fclose(o))return 9;
 printf("code range %u..%u mean RGB %llu %llu %llu\n",lo,hi,
  (unsigned long long)(sums[0]/W/H),(unsigned long long)(sums[1]/W/H),(unsigned long long)(sums[2]/W/H));
 free(row);free(raw);return 0;
}
