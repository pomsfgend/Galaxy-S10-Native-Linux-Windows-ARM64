# UEFI #119 — qualified offline BCD

Full firmware build RC0, 63 PE components, structural BOOT pass. Four changed ARM64 translation units compile RC0; mocked actual-byte GPT/BCD/BootMgr fixture 15/15. Standard Microsoft WMI offline BCD qualified binding independently verified five records: existing ESP reference preserved; loader device/osdevice and resume device/filedevice assigned the planned Windows partition. No actual disk/partition GUID, BCD bytes, private plan hash, firmware binary or generated binding/pinned payload headers are published. Windows route uses ordinary documented boot manager admission with GPT/BCD validation and durable bounded diagnostic logs; actual Windows kernel or UFS runtime not established. Linux baseline/v9/Semco choices retained. Source-only review archive, not a standalone deployable firmware image.

[Progress](../../PROJECT-PROGRESS.md)
