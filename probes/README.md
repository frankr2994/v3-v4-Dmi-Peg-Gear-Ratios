# EFI probe source

- ClockProbe.c, BclkProbe.c, ClockEvidence.h and ClockCatalog.h capture F23c clock and visibility evidence.
- IccForm.c inspects the live HII menu and ICC settings.
- StrapTest.c stages clock settings and contains separate live H_GS and ICC SetCurrent experiments.
- IccHandoff.h contains the handoff inspection used by the ICC_BOOT_TRACE build.
- GearProbe.c is a historical experiment. Its GEAR-000 verdict incorrectly claims a WRMSR failure when the write was skipped. Treat its conclusions as historical.
- BuildClockCatalog.mjs generates ClockCatalog.h from the included IFR and variable exports.

The EFI applications use x64 UEFI calling conventions and Clang/LLD. Build the ClockProbe with IccForm.c compiled with `-Defi_main=icc_shell_main`, then link with `/subsystem:efi_application /entry:efi_main /nodefaultlib`. Build StrapTest.c as an EFI application with the same linker flags. Compile StrapTest.c with `-DICC_HANDOFF_PROBE` for the read-only IccBootTrace application. The binaries require validation on the target firmware after rebuilding.
