/* RAC5 role
 * Symbol: func_01ED32C0
 * Name: PutPrintfCharacter
 * Kind: descriptive
 * Subsystem: Kernel library / Debug output
 * Confidence: high
 * Behavior: Output function of scePrintf: passes every character except the
 *   final zero to func_01ED2258 and returns 1.
 * Evidence: scePrintf gives this body to the body at 0x01ED25A8, which
 *   formats the text. The first two parameters are not read.
 * Scope: SCUS_976.15, BOOT 0x01ED32C0, one placement
 */

/* USA boot 0x01ED32C0, 40 bytes. */
extern void func_01ED2258(int ch);

int func_01ED32C0(void *context, unsigned int *remaining, int ch)
{
    if (ch != 0)
        func_01ED2258(ch);
    return 1;
}
