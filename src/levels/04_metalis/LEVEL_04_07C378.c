/* RAC5 role
 * Symbol: func_07C378
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_076940, func_07BC28 and func_077950 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_07BC70 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x07C378; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x07C378 */
extern void func_077068(void *object);
extern void func_07BC70(void *object);
extern void func_077798(void);
extern void func_076940(void *object, int value);
extern void func_07BC28(void *object, int value);
extern void func_077950(void *object, int value);

void func_07C378(void *object, int value, int target)
{
    if (target == (int)(void *)func_077068) {
        func_076940(object, value);
    } else if (target == (int)(void *)func_07BC70) {
        func_07BC28(object, value);
    } else if (target == (int)(void *)func_077798) {
        func_077950(object, value);
    }
}
