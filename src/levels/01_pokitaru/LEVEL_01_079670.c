/* RAC5 role
 * Symbol: func_079670
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_074380, func_078F20 and func_0753B8 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_078F68 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x079670; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x079670 */
extern void func_074AA8(void *object);
extern void func_078F68(void *object);
extern void func_075200(void);
extern void func_074380(void *object, int value);
extern void func_078F20(void *object, int value);
extern void func_0753B8(void *object, int value);

void func_079670(void *object, int value, int target)
{
    if (target == (int)(void *)func_074AA8) {
        func_074380(object, value);
    } else if (target == (int)(void *)func_078F68) {
        func_078F20(object, value);
    } else if (target == (int)(void *)func_075200) {
        func_0753B8(object, value);
    }
}
