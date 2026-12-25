#ifndef G973F_WINPLAN_H
#define G973F_WINPLAN_H
#include <stdint.h>
#include <stdbool.h>
typedef struct {uint32_t d1;uint16_t d2,d3;uint8_t d4[8];} plan_id;
typedef enum {PLAN_ECO,PLAN_BALANCED,PLAN_PERFORMANCE,PLAN_COUNT} plan_mode;
extern const plan_id stock_plans[PLAN_COUNT];
typedef struct {
 void *ctx;bool(*get)(void*,plan_id*);bool(*available)(void*,const plan_id*);
 bool(*allowed)(void*,const plan_id*);bool(*set)(void*,const plan_id*);
} plan_io;
typedef enum {PLAN_OK,PLAN_UNAVAILABLE,PLAN_DENIED,PLAN_NO_STATUS,PLAN_RESTORED,PLAN_ROLLBACK_FAILED} plan_result;
bool plan_equal(const plan_id*,const plan_id*);
plan_result plan_select(const plan_io*,plan_mode);
#endif
