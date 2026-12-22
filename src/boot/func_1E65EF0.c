/* RAC5 role
 * Symbol: func_1E65EF0
 * Name: ShutDownModules
 * Kind: descriptive
 * Subsystem: Startup / Shutdown
 * Confidence: high
 * Behavior: Shuts the disc layer down, then stops and unloads the I/O processor
 *   modules. The result of the unload is ignored.
 * Evidence: main calls this body after its loop. UMD_Deinit__Fv and
 *   stopAndUnloadModules__Fv are boot symbols.
 * Scope: SCUS_976.15, BOOT 0x01E65EF0, one placement
 */

/* USA boot 0x01E65EF0, 36 bytes. Called once. */
extern void UMD_Deinit__Fv(void);
extern int stopAndUnloadModules__Fv(void);

void func_1E65EF0(void) {
    UMD_Deinit__Fv();
    stopAndUnloadModules__Fv();
}
