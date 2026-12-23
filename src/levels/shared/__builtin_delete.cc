/* RAC5 role
 * Symbol: __builtin_delete
 * Name: __builtin_delete
 * Kind: recovered
 * Subsystem: C++ runtime / Memory
 * Confidence: high
 * Behavior: The C++ operator delete. It passes the pointer to free, a null
 *   pointer does nothing. An exception that would leave the function goes
 *   through the check of its empty exception specification and ends the
 *   program.
 * Evidence: The boot symbol table names the same body __builtin_delete. Its
 *   landing pads call __throw, __start_cp_handler, __check_eh_spec,
 *   __cp_pop_exception and terminate, and its exception table and frame record
 *   are registered by the module.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x024180, LEVEL_01.REL + 0x1EB380,
 *   LEVEL_02.REL + 0x200018 and 18 more placements of this source; 21 complete
 *   USA placements share this behavior
 */

/* FRONTEND.REL:0x024180 */
extern "C" void free(void *block);

extern "C" void __builtin_delete(void *block) throw()
{
    if (block)
        free(block);
}
