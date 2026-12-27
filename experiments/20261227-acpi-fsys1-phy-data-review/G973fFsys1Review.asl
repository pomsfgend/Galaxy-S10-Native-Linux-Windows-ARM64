// Review-only ACPI resource data, not a Device or a PnP assignment.
// Exact cf43 Exynos9820 DT providers; no HID/IRQ/power methods or activation.
DefinitionBlock ("", "SSDT", 2, "SAMSUN", "G973FFSY", 1)
{
    Scope (\_SB)
    {
        // FSYS1 CMU is a shared provider, not a UFS-private range.
        Name (FS1R, ResourceTemplate () {
            Memory32Fixed (ReadWrite, 0x13C00000, 0x00010000)
        })
        // Alternative future PHY owner descriptor only. Existing UFS0._CRS
        // already includes this range; never assign to two PnP devices.
        Name (PHYR, ResourceTemplate () {
            Memory32Fixed (ReadWrite, 0x13D64000, 0x00000800)
        })
    }
}
