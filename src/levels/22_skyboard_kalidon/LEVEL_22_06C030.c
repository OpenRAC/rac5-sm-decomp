/* RAC5 role
 * Symbol: func_06C030
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_069C10, func_06B8E0 and func_06AC20 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_06B928 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x06C030; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x06C030 */
extern void func_06A338(void *object);
extern void func_06B928(void *object);
extern void func_06AA68(void);
extern void func_069C10(void *object, int value);
extern void func_06B8E0(void *object, int value);
extern void func_06AC20(void *object, int value);

void func_06C030(void *object, int value, int target)
{
    if (target == (int)(void *)func_06A338) {
        func_069C10(object, value);
    } else if (target == (int)(void *)func_06B928) {
        func_06B8E0(object, value);
    } else if (target == (int)(void *)func_06AA68) {
        func_06AC20(object, value);
    }
}
