#ifndef G973F_REPORT_FOOTER_H
#define G973F_REPORT_FOOTER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Append canonical ASCII + a single LF, without firmware PrintLib's
 * automatic CRLF expansion. Body CRC is supplied by UEFI CalculateCrc32. */
bool g973f_report_finish(char*,size_t,size_t,uint32_t,size_t*);
#endif
