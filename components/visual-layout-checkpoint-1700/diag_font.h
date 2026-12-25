#ifndef G973F_FONT_H
#define G973F_FONT_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
/* BGRA 32bit pixel buffer, a single text row; no GOP or MMIO access. */
bool g973f_diag_line(uint32_t*,size_t,unsigned,unsigned,unsigned,const char*,uint32_t,uint32_t);
unsigned g973f_diag_scale(unsigned,unsigned,unsigned,unsigned);
#endif
