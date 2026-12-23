/* RAC5 role
 * Symbol: func_070948
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_06E0A0, func_0701F8 and func_06F0B0 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_070240 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x070948; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x070948 */
extern void func_06E7C8(void *object);
extern void func_070240(void *object);
extern void func_06EEF8(void);
extern void func_06E0A0(void *object, int value);
extern void func_0701F8(void *object, int value);
extern void func_06F0B0(void *object, int value);

void func_070948(void *object, int value, int target)
{
    if (target == (int)(void *)func_06E7C8) {
        func_06E0A0(object, value);
    } else if (target == (int)(void *)func_070240) {
        func_0701F8(object, value);
    } else if (target == (int)(void *)func_06EEF8) {
        func_06F0B0(object, value);
    }
}
