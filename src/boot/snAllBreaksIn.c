/* RAC5 role
 * Symbol: snAllBreaksIn
 * Name: snAllBreaksIn
 * Kind: recovered
 * Subsystem: Runtime / SN modules
 * Confidence: medium
 * Behavior: Does nothing and returns. It is an empty hook of the module
 *   loader for a debugger.
 * Evidence: The boot symbol table and the table of exported names both name
 *   this address. snDllLoaded and snDllUnload call it after they have changed
 *   the symbols of a module. They declare a result and do not read it. That a
 *   debugger replaces or watches it is inferred from the name.
 * Scope: SCUS_976.15, BOOT 0x01E9BF50, one placement
 */

/* USA boot 0x01E9BF50, 12 bytes. Empty in the retail game. Called after a
 * module is linked or unlinked. Its callers declare a result and do not read
 * it; the game sets none.
 */
int snAllBreaksIn(void)
{
    /* FAKEMATCH: one empty instruction. Retail has it in front of the return, which no compiler of the project gives
     * from C; the directives keep the assembler from moving it behind the return. That a debugger sets a breakpoint
     * here is a guess. */
    __asm__ __volatile__(".set noreorder\n\tnop\n\t.set reorder");
}
