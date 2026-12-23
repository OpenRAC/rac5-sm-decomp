/* RAC5 role
 * Symbol: func_05E718
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_05C9D8, func_05DFC8 and func_05D880 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_05E010 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x05E718, LEVEL_21.REL + 0x05E718; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x05E718 */
extern void func_05D100(void *object);
extern void func_05E010(void *object);
extern void func_05D6C8(void);
extern void func_05C9D8(void *object, int value);
extern void func_05DFC8(void *object, int value);
extern void func_05D880(void *object, int value);

void func_05E718(void *object, int value, int target)
{
    if (target == (int)(void *)func_05D100) {
        func_05C9D8(object, value);
    } else if (target == (int)(void *)func_05E010) {
        func_05DFC8(object, value);
    } else if (target == (int)(void *)func_05D6C8) {
        func_05D880(object, value);
    }
}
