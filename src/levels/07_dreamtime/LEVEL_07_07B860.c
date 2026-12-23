/* RAC5 role
 * Symbol: func_07B860
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_076598, func_07B110 and func_0775A8 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_07B158 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x07B860; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x07B860 */
extern void func_076CC0(void *object);
extern void func_07B158(void *object);
extern void func_0773F0(void);
extern void func_076598(void *object, int value);
extern void func_07B110(void *object, int value);
extern void func_0775A8(void *object, int value);

void func_07B860(void *object, int value, int target)
{
    if (target == (int)(void *)func_076CC0) {
        func_076598(object, value);
    } else if (target == (int)(void *)func_07B158) {
        func_07B110(object, value);
    } else if (target == (int)(void *)func_0773F0) {
        func_0775A8(object, value);
    }
}
