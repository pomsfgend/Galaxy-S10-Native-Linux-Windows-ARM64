#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
typedef unsigned long efi_uintn_t;typedef int efi_guid_t;
struct efi_configuration_table { efi_guid_t guid; const void *table;};
static struct {struct efi_configuration_table *tables;efi_uintn_t nr_tables;} systab;
static const efi_guid_t efi_guid_fdt=1,g973_legacy_guid=2,g973_acpi_guid=3;
static int guidcmp(const efi_guid_t *a,const efi_guid_t *b){return *a-*b;}
static bool g973_sole_acpi(const void *rsdp)
{
 efi_uintn_t i;
 unsigned int roots = 0;
 if (!rsdp || !systab.tables || !systab.nr_tables || systab.nr_tables > 1024)
  return false;
 for (i = 0; i < systab.nr_tables; ++i) {
  const struct efi_configuration_table *t = &systab.tables[i];
  if (!guidcmp(&t->guid, &efi_guid_fdt) ||
      !guidcmp(&t->guid, &g973_legacy_guid))
   return false;
  if (!guidcmp(&t->guid, &g973_acpi_guid)) {
   if (t->table != rsdp)
    return false;
   ++roots;
  }
 }
 return roots == 1;
}
int main(void){int a=0,b=0;struct efi_configuration_table t[3]={{3,&a},{4,&b},{4,&b}};systab.tables=t;systab.nr_tables=2;assert(g973_sole_acpi(&a));assert(!g973_sole_acpi(&b));assert(!g973_sole_acpi(NULL));t[1]=(struct efi_configuration_table){1,NULL};assert(!g973_sole_acpi(&a));t[1]=(struct efi_configuration_table){2,NULL};assert(!g973_sole_acpi(&a));t[1]=(struct efi_configuration_table){3,&a};assert(!g973_sole_acpi(&a));t[1]=(struct efi_configuration_table){3,&b};assert(!g973_sole_acpi(&a));t[0].guid=4;t[1].guid=4;assert(!g973_sole_acpi(&a));systab.nr_tables=1025;assert(!g973_sole_acpi(&a));systab.tables=NULL;assert(!g973_sole_acpi(&a));puts("10 configuration-list cases PASS");}