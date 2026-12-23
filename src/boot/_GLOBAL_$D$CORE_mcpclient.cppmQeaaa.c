/* RAC5 role
 * Symbol: GLOBAL_D_CORE_mcpclient
 * Name: GLOBAL_D_CORE_mcpclient
 * Kind: recovered
 * Subsystem: Memory card screen / Startup
 * Confidence: high
 * Behavior: Destroys the static objects of the source file
 *   CORE/mcpclient.cpp at the default priority.
 * Evidence: The boot symbol table names this address after the source file;
 *   the C name leaves out the characters that C does not allow. It passes 0
 *   and the priority 0xFFFF to func_01E65248, which handles the vector and the
 *   shared globals of that file.
 * Scope: SCUS_976.15, BOOT 0x01E653E0, one placement
 */

/* USA boot 0x01E653E0, 32 bytes. */
extern void func_01E65248(int initialize, unsigned int priority);

void GLOBAL_D_CORE_mcpclient(void) __asm__("_GLOBAL_$D$CORE_mcpclient.cppmQeaaa");

void GLOBAL_D_CORE_mcpclient(void) {
    func_01E65248(0, 0xFFFF);
}
