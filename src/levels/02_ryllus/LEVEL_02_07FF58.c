/* RAC5 role
 * Symbol: func_07FF58
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_07AC68, func_07F808 and func_07BCA0 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_07F850 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x07FF58; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x07FF58 */
extern void func_07B390(void *object);
extern void func_07F850(void *object);
extern void func_07BAE8(void);
extern void func_07AC68(void *object, int value);
extern void func_07F808(void *object, int value);
extern void func_07BCA0(void *object, int value);

void func_07FF58(void *object, int value, int target)
{
    if (target == (int)(void *)func_07B390) {
        func_07AC68(object, value);
    } else if (target == (int)(void *)func_07F850) {
        func_07F808(object, value);
    } else if (target == (int)(void *)func_07BAE8) {
        func_07BCA0(object, value);
    }
}
