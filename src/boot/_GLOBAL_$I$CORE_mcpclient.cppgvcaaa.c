/* RAC5 role
 * Symbol: GLOBAL_I_CORE_mcpclient
 * Name: GLOBAL_I_CORE_mcpclient
 * Kind: recovered
 * Subsystem: Memory card screen / Startup
 * Confidence: high
 * Behavior: Constructs the static objects of the source file
 *   CORE/mcpclient.cpp at the default priority.
 * Evidence: The boot symbol table names this address after the source file;
 *   the C name leaves out the characters that C does not allow. It passes 1
 *   and the priority 0xFFFF to func_01E65248, which handles the vector and the
 *   shared globals of that file.
 * Scope: SCUS_976.15, BOOT 0x01E653C0, one placement
 */

/* USA boot 0x01E653C0, 32 bytes. */
extern void func_01E65248(int initialize, unsigned int priority);

void GLOBAL_I_CORE_mcpclient(void) __asm__("_GLOBAL_$I$CORE_mcpclient.cppgvcaaa");

void GLOBAL_I_CORE_mcpclient(void) {
    func_01E65248(1, 0xFFFF);
}
