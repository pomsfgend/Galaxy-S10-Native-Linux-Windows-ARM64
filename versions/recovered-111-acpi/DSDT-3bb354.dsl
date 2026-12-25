/*
 * Intel ACPI Component Architecture
 * AML/ASL+ Disassembler version 20230628 (64-bit version)
 * Copyright (c) 2000 - 2023 Intel Corporation
 * 
 * Disassembling to symbolic ASL+ operators
 *
 * Reconstructed from an exact user-owned compiled ACPI table; not original source.
 *
 * Original Table Header:
 *     Signature        "DSDT"
 *     Length           0x00000046 (70)
 *     Revision         0x02
 *     Checksum         0x2F
 *     OEM ID           "SAMSUN"
 *     OEM Table ID     "G973FUP "
 *     OEM Revision     0x00000001 (1)
 *     Compiler ID      "INTL"
 *     Compiler Version 0x20250404 (539296772)
 */
DefinitionBlock ("", "DSDT", 2, "SAMSUN", "G973FUP ", 0x00000001)
{
    Scope (_SB)
    {
        Device (CPU0)
        {
            Name (_HID, "ACPI0007" /* Processor Device */)  // _HID: Hardware ID
            Name (_UID, Zero)  // _UID: Unique ID
        }
    }
}

