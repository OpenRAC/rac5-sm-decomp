/* RAC5 role
 * Symbol: func_079468
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Stores the update callback that a status effect has replaced.
 *   The third argument is the callback of the effect; for one of three effects
 *   the given word is stored in the entry of the object, or in the animation
 *   record of the object when it has no entry.
 * Evidence: func_074170, func_078D18 and func_0751A8 look an object up in
 *   the table of one effect and store the word. LEVEL_01:0x079568 uses it to
 *   take one callback out of a chain. func_078D60 draws sparkles on the bones
 *   of an object; the other two effects are not described yet.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x079468; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x079468 */
extern void func_074898(void *object);
extern void func_078D60(void *object);
extern void func_074FF0(void);
extern void func_074170(void *object, int value);
extern void func_078D18(void *object, int value);
extern void func_0751A8(void *object, int value);

void func_079468(void *object, int value, int target)
{
    if (target == (int)(void *)func_074898) {
        func_074170(object, value);
    } else if (target == (int)(void *)func_078D60) {
        func_078D18(object, value);
    } else if (target == (int)(void *)func_074FF0) {
        func_0751A8(object, value);
    }
}
