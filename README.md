# Xeon E5 v3/v4 DMI/PEG and BCLK research

Research into BCLK straps and DMI/PEG clock dividers on Intel Xeon E5-2600 v3/v4 platforms. The tested machine is a Gigabyte GA-X99-UD4P running F23c with an E5-2697A v4. The goal is to determine whether a 125 MHz BCLK strap and an appropriate DMI/PEG divider can be applied and verified.

The tests staged 125.04 MHz with a 5:4 divider, but after reset the ICC current and boot readbacks returned to 100 MHz and 5:5. A later ICC SetCurrent request returned 0x1C, which the firmware driver produces when the requested divider differs from the current divider. A working 125 MHz strap on this CPU remains unverified.

- [Research and findings](research/F23c%20Firmware%20Research.md)
- [Probe sources and build notes](probes/README.md)
- [Captured results](results/README.md)
- [Firmware IFR and baseline variable references](references/README.md)
- [External applications](TOOLS.md)

UEFI source in this repository is experimental and specific to the investigated firmware. StrapTest includes actions that change ME clock settings and reset the machine. Its watchdog recovery and any resulting DMI/PEG clock behavior require hardware verification.
