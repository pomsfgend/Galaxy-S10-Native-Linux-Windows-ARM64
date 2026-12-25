DefinitionBlock ("", "DSDT", 2, "S10   ", "G973FUP ", 1)
{
    Scope (\_SB)
    {
        Device (CPU0)
        {
            Name (_HID, "ACPI0007")
            Name (_UID, Zero)
            Name (_STA, 0x0F)
        }
    }
}
