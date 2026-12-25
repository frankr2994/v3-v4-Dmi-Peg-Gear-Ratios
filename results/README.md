# Captured results

CLOCK-000 through CLOCK-004 record firmware conditions, CPU registers, provider state and SMBus readback. GEAR-000 records a guarded MSR read and ICC capability query. STRAP-000 through STRAP-005 document staged settings and the isolated late H_GS and ICC SetCurrent trials. HANDOFF-000 through HANDOFF-003 record post-reset ME registers and the retained `0x2400`-byte PEI/DXE clock handoff HOB across baseline (`0x00000200`) and staged (`0x00000201`) boots. The research document interprets these captures and identifies uncertain conclusions.
