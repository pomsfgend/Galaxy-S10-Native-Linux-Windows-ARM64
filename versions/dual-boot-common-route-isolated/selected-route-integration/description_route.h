/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef G973F_EFI_DESCRIPTION_ROUTE_H
#define G973F_EFI_DESCRIPTION_ROUTE_H
/* No platform addresses. Prepared pointers are owned, validated and retained
 * by ordinary firmware FDT/ACPI publishers; this helper does not allocate,
 * parse, free, modify memory reservations or start an image. */
enum route_choice { ROUTE_DEFAULT, ROUTE_LINUX_CHOICE, ROUTE_WINDOWS_CHOICE };
enum route_kind { ROUTE_FDT, ROUTE_ACPI };
enum route_result { ROUTE_READY, ROUTE_EXISTING_LINUX, ROUTE_MISSING, ROUTE_CONFLICT,
                    ROUTE_OPERATION_FAILED, ROUTE_ROLLBACK_FAILED };
struct route_pair { void *fdt; void *acpi; };
struct route_ops {
    int (*read)(void *ctx,struct route_pair *pair);
    int (*set)(void *ctx,enum route_kind kind,void *pointer);
};
static inline void *route_get(struct route_pair p,enum route_kind kind)
{ return kind==ROUTE_FDT?p.fdt:p.acpi; }
static inline int route_pair_equal(struct route_pair a,struct route_pair b)
{ return a.fdt==b.fdt&&a.acpi==b.acpi; }
static inline enum route_result route_select(enum route_choice choice, struct route_pair prepared,
                                             const struct route_ops *ops, void *ctx)
{
    struct route_pair old={0},current={0},wanted={0};
    enum route_kind kind,other;
    void *p,*old_other;
    if(choice==ROUTE_DEFAULT)return ROUTE_EXISTING_LINUX; /* native unchanged */
    if(choice!=ROUTE_LINUX_CHOICE&&choice!=ROUTE_WINDOWS_CHOICE)return ROUTE_CONFLICT;
    if(!ops||!ops->read||!ops->set)return ROUTE_CONFLICT;
    kind=choice==ROUTE_LINUX_CHOICE?ROUTE_FDT:ROUTE_ACPI;
    other=kind==ROUTE_FDT?ROUTE_ACPI:ROUTE_FDT;
    p=route_get(prepared,kind);
    /* Missing board ACPI readiness must leave already proven DT untouched. */
    if(!p)return ROUTE_MISSING;
    if(ops->read(ctx,&old))return ROUTE_OPERATION_FAILED;
    /* Do not overwrite or remove foreign descriptors. Never publish both. */
    if((old.fdt&&old.acpi)||(old.fdt&&old.fdt!=prepared.fdt)||(old.acpi&&old.acpi!=prepared.acpi))return ROUTE_CONFLICT;
    if(kind==ROUTE_FDT)wanted.fdt=p;else wanted.acpi=p;
    if(route_pair_equal(old,wanted))return ROUTE_READY;
    old_other=route_get(old,other);
    if(old_other&&ops->set(ctx,other,0))return ROUTE_OPERATION_FAILED;
    if(ops->set(ctx,kind,p)==0&&!ops->read(ctx,&current)&&route_pair_equal(current,wanted))return ROUTE_READY;
    /* Restore only known owned pointers, and only if current state is known.
     * This is not a success path even if prior descriptor was restored. */
    if(ops->read(ctx,&current))return ROUTE_ROLLBACK_FAILED;
    if(route_pair_equal(current,old))return ROUTE_OPERATION_FAILED;
    if(route_get(current,other)|| (route_get(current,kind)&&route_get(current,kind)!=p))return ROUTE_ROLLBACK_FAILED;
    if(route_get(current,kind)&&ops->set(ctx,kind,0))return ROUTE_ROLLBACK_FAILED;
    if(old_other&&ops->set(ctx,other,old_other))return ROUTE_ROLLBACK_FAILED;
    if(ops->read(ctx,&current)||!route_pair_equal(current,old))return ROUTE_ROLLBACK_FAILED;
    return ROUTE_OPERATION_FAILED;
}
#endif
