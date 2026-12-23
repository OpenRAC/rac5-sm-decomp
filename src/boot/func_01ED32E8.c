/* RAC5 role
 * Symbol: func_01ED32E8
 * Name: PutKprintfCharacter
 * Kind: descriptive
 * Subsystem: Kernel library / Debug output
 * Confidence: high
 * Behavior: Output function of kprintf: passes every character except the
 *   final zero to func_01ED2308 and returns 1.
 * Evidence: Kprintf gives this body to the body at 0x01ED25A8, which formats
 *   the text. The first two parameters are not read.
 * Scope: SCUS_976.15, BOOT 0x01ED32E8, one placement
 */

/* USA boot 0x01ED32E8, 40 bytes. */
extern void func_01ED2308(int ch);

int func_01ED32E8(void *context, unsigned int *remaining, int ch)
{
    if (ch != 0)
        func_01ED2308(ch);
    return 1;
}
