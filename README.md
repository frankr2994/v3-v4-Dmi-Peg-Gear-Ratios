# Xeon E5 v3/v4 DMI/PEG and BCLK research

Research into BCLK straps and DMI/PEG clock dividers on Intel Xeon E5-2600 v3/v4 platforms. The tested machine is a Gigabyte GA-X99-UD4P running F23c with an E5-2697A v4. The goal is to determine whether a 125 MHz BCLK strap and an appropriate DMI/PEG divider can be applied and verified.

The tests staged 125.04 MHz with a 5:4 divider and transitioned the post-reset ME shadow from `0x00000200` to `0x00000201`, but `IccBootTrace v2` (`HANDOFF-002` / `HANDOFF-003`) confirmed that stock F23c PEI skips the pre-DRAM `H_GS = 0x60000001` ramp at `0xFFC29462` (`+0x6393 == 0`), after which `IccPlatform` (`0x1FD0`) restores `Clock 1 Boot` to 100 MHz and 5:5 in DXE. Late-DXE `H_GS` and `SetCurrentClockSettings` (`0x1C`) trials did not shift the clock. Testing stock `F22` (older Broadwell-EP microcode) and a bounded pre-`MeUma` PEI patch are the next research steps.

- [Research and findings](research/F23c%20Firmware%20Research.md)
- [Probe sources and build notes](probes/README.md)
- [Captured results](results/README.md)
- [Firmware IFR and baseline variable references](references/README.md)
- [External applications](TOOLS.md)

UEFI source in this repository is experimental and specific to the investigated firmware. StrapTest includes actions that change ME clock settings and reset the machine. Its watchdog recovery and any resulting DMI/PEG clock behavior require hardware verification.
