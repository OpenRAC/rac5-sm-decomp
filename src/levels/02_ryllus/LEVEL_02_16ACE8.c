/* RAC5 role
 * Symbol: func_16ACE8
 * Name: EnterSelectedState
 * Kind: descriptive
 * Subsystem: Moby / State machine
 * Confidence: high
 * Behavior: Chooses the next state of an object with func_16B2F0 and passes
 *   the object, its current state byte and the chosen state to func_1698B8.
 * Evidence: The current state is the byte at +0x45 that func_16B2F0 also
 *   reads. Other callers of func_1698B8 pass it the same pair of states. The
 *   class of the object is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16ACE8; one complete USA placement
 */

/* LEVEL_02.REL:0x16ACE8 */
extern int func_16B2F0(char *);
extern void func_1698B8(char *, unsigned char, int);

void func_16ACE8(char *record)
{
    int value = func_16B2F0(record);
    func_1698B8(record, record[0x45], value);
}
