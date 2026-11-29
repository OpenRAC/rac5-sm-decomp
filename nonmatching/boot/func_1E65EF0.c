/* USA SCUS_976.15 boot: unnamed function at 0x01E65EF0, called from main
 * after the main loop ends.
 * Observed body is 36 bytes, 0x01E65EF0..0x01E65F14, through the return and
 * its delay slot, followed by one zero alignment word at 0x01E65F14 before
 * stopAndUnloadModules__Fv at 0x01E65F18.
 * Measured 28 November 2026: gnu-ee-trial and the default pinned route, -O2
 * -G0, default GNU assembler, both reproduce all 36 bytes in an isolated
 * object compare with relocations resolved against retail symbols
 * (FULL_EXACT).
 * The function shuts UMD down and stops and unloads the IOP modules,
 * discarding the result. The name is an address placeholder, not a
 * recovered symbol. No complete-program gate, acceptance or matching credit
 * claimed.
 */
extern void UMD_Deinit__Fv(void);
extern int stopAndUnloadModules__Fv(void);

void func_1E65EF0(void) {
    UMD_Deinit__Fv();
    stopAndUnloadModules__Fv();
}
