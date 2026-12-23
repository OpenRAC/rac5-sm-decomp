/* RAC5 role
 * Symbol: func_076178
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_070EB0, func_075A28 and func_071EC0 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_075A70 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x076178; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x076178 */
extern void func_0715D8(void *object);
extern void func_075A70(void *object);
extern void func_071D08(void);
extern void func_070EB0(void *object, int value);
extern void func_075A28(void *object, int value);
extern void func_071EC0(void *object, int value);

void func_076178(void *object, int value, int target)
{
    if (target == (int)(void *)func_0715D8) {
        func_070EB0(object, value);
    } else if (target == (int)(void *)func_075A70) {
        func_075A28(object, value);
    } else if (target == (int)(void *)func_071D08) {
        func_071EC0(object, value);
    }
}
