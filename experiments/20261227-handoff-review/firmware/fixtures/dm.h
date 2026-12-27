#pragma once
#include <stdint.h>
#include <stddef.h>
typedef uint64_t u64,fdt_size_t,fdt_addr_t;typedef uint32_t u32;struct udevice{int active;};
#define device_active(dev) ((dev)->active)
