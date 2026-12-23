/* RAC5 role
 * Symbol: func_080EF8
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_07B498, func_0807A8 and func_07C4D0 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_0807F0 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x080EF8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x080EF8 */
extern void func_07BBC0(void *object);
extern void func_0807F0(void *object);
extern void func_07C318(void);
extern void func_07B498(void *object, int value);
extern void func_0807A8(void *object, int value);
extern void func_07C4D0(void *object, int value);

void func_080EF8(void *object, int value, int target)
{
    if (target == (int)(void *)func_07BBC0) {
        func_07B498(object, value);
    } else if (target == (int)(void *)func_0807F0) {
        func_0807A8(object, value);
    } else if (target == (int)(void *)func_07C318) {
        func_07C4D0(object, value);
    }
}
