/* RAC5 role
 * Symbol: func_073DD8
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_06E3A0, func_073688 and func_06F3B0 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_0736D0 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x073DD8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x073DD8 */
extern void func_06EAC8(void *object);
extern void func_0736D0(void *object);
extern void func_06F1F8(void);
extern void func_06E3A0(void *object, int value);
extern void func_073688(void *object, int value);
extern void func_06F3B0(void *object, int value);

void func_073DD8(void *object, int value, int target)
{
    if (target == (int)(void *)func_06EAC8) {
        func_06E3A0(object, value);
    } else if (target == (int)(void *)func_0736D0) {
        func_073688(object, value);
    } else if (target == (int)(void *)func_06F1F8) {
        func_06F3B0(object, value);
    }
}
