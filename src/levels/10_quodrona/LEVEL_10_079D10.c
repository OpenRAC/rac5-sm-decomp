/* RAC5 role
 * Symbol: func_079D10
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_074A20, func_0795C0 and func_075A58 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_079608 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x079D10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x079D10 */
extern void func_075148(void *object);
extern void func_079608(void *object);
extern void func_0758A0(void);
extern void func_074A20(void *object, int value);
extern void func_0795C0(void *object, int value);
extern void func_075A58(void *object, int value);

void func_079D10(void *object, int value, int target)
{
    if (target == (int)(void *)func_075148) {
        func_074A20(object, value);
    } else if (target == (int)(void *)func_079608) {
        func_0795C0(object, value);
    } else if (target == (int)(void *)func_0758A0) {
        func_075A58(object, value);
    }
}
