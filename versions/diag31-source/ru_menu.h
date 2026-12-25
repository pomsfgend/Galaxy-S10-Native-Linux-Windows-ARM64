#ifndef G973F_RU_MENU_H
#define G973F_RU_MENU_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#define RU_LINES 48
#define RU_TEXT 256
#define RU_ROWS 128
typedef enum {RU_BODY,RU_TITLE,RU_SUBTITLE,RU_ITEM,RU_FOOTER,RU_GAP} ru_style;
typedef struct {uint16_t Text[RU_TEXT];unsigned Length;ru_style Style;bool Selected;} ru_line;
typedef struct {ru_line Lines[RU_LINES];unsigned Count;bool Overflow;} ru_page;
typedef struct {unsigned Line,Start,Length,Y,H,Scale;bool First,Last;} ru_row;
typedef struct {ru_row Rows[RU_ROWS];unsigned Count,Width,Height,PanelW,X,Used;} ru_layout;
void ru_reset(ru_page*);
bool ru_add(ru_page*,const uint16_t*,ru_style,bool);
bool ru_fit(const ru_page*,unsigned,unsigned,ru_layout*);
bool ru_draw(const ru_page*,const ru_layout*,unsigned,uint32_t*,size_t);
#define RU_BACKGROUND 0x00101828u
#endif
