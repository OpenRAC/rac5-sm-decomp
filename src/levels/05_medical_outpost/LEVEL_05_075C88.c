/* RAC5 role
 * Symbol: func_075C88
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_0733B8, func_075538 and func_0743F0 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_075580 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x075C88; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x075C88 */
extern void func_073AE0(void *object);
extern void func_075580(void *object);
extern void func_074238(void);
extern void func_0733B8(void *object, int value);
extern void func_075538(void *object, int value);
extern void func_0743F0(void *object, int value);

void func_075C88(void *object, int value, int target)
{
    if (target == (int)(void *)func_073AE0) {
        func_0733B8(object, value);
    } else if (target == (int)(void *)func_075580) {
        func_075538(object, value);
    } else if (target == (int)(void *)func_074238) {
        func_0743F0(object, value);
    }
}
