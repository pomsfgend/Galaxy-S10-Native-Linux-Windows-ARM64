#ifndef G973F_SPLASH_PLAYER_H
#define G973F_SPLASH_PLAYER_H
#include <stddef.h>
#include <stdint.h>
#define GS_MAX_BYTES 262144u
#define GS_DISPLAY_WIDTH 1440u
#define GS_DISPLAY_HEIGHT 3040u
#define GS_PIXELS ((size_t)GS_DISPLAY_WIDTH*GS_DISPLAY_HEIGHT)
/* Pixel struct is standard EFI_GRAPHICS_OUTPUT_BLT_PIXEL layout. */
typedef struct { uint8_t Blue,Green,Red,Reserved; } gs_pixel;
typedef struct { const uint8_t *bytes; size_t length; uint16_t width,height,count,colors; uint32_t duration; int last; int stopped; } gs_player;
typedef enum {GS_BAD=-1,GS_IDLE=0,GS_FRAME=1,GS_STOP=2} gs_result;
/* Entire immutable input is validated before accepting playback. No allocations. */
int gs_open(gs_player *p,const uint8_t *b,size_t n);
/* Only ordinary application-context callsites, never high TPL callback. Caller must
 * first stop on alert/error/menu ready, then present the text using normal UI.
 * elapsed_ms uses a monotonic timer. No waits, bus access or I/O here. */
gs_result gs_tick(gs_player *p,uint32_t elapsed_ms,int alert_or_menu,gs_pixel *out,size_t count);
void gs_stop(gs_player *p);
#endif
