/* RAC5 role
 * Symbol: snNotifyDebugger
 * Name: snNotifyDebugger
 * Kind: recovered
 * Subsystem: Runtime / SN modules
 * Confidence: medium
 * Behavior: Does nothing and returns. It is an empty hook of the module
 *   loader for a debugger.
 * Evidence: The boot symbol table and the table of exported names both name
 *   this address. snDllLoaded calls it behind the load of a module and
 *   snDllUnload behind the unload, both while the flag at 0x01EFAEA0 (notify)
 *   is 0; at 1 they print a message. That a debugger replaces or watches it is
 *   inferred from the name.
 * Scope: SCUS_976.15, BOOT 0x01E9BF30, one placement
 */

/* USA boot 0x01E9BF30, 12 bytes. Empty in the retail game. Called after a
 * module is loaded or unloaded while the flag notify is 0.
 */
void snNotifyDebugger(void)
{
    /* FAKEMATCH: one empty instruction. Retail has it in front of the return, which no compiler of the project gives
     * from C; the directives keep the assembler from moving it behind the return. That a debugger sets a breakpoint
     * here is a guess. */
    __asm__ __volatile__(".set noreorder\n\tnop\n\t.set reorder");
}
