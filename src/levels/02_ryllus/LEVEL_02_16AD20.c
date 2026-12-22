/* RAC5 role
 * Symbol: func_16AD20
 * Name: FlagAndEnterSelectedState
 * Kind: descriptive
 * Subsystem: Moby / State machine
 * Confidence: high
 * Behavior: Sets bit 3 in the flag word of an object, chooses its next state
 *   with func_16B2F0 and passes the object, its current state byte and the
 *   chosen state to func_1698B8.
 * Evidence: The flag word is at +0x64 and the current state byte at +0x45,
 *   which func_16B2F0 also reads. The meaning of the flag bit and the class of
 *   the object are not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16AD20; one complete USA placement
 */

/* LEVEL_02:0x16AD20 -- sets flag 8 in a record word, calls a helper, then passes the helper result to a second helper. */
extern int func_16B2F0(char *);
extern void func_1698B8(char *, int, int);
void func_16AD20(char *record)
{
    int r;
    *(unsigned int *)(record + 100) |= 8;
    r = func_16B2F0(record);
    func_1698B8(record, (unsigned char)record[0x45], r);
}
