/* RAC5 role
 * Symbol: func_05E6B0
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_05CA50, func_05DFA8 and func_05D8C8 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_05E010 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x05E6B0, LEVEL_21.REL + 0x05E6B0; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x05E6B0 */
extern void func_05D100(void *object);
extern void func_05E010(void *object);
extern void func_05D6C8(void);
extern int func_05CA50(void *key);
extern int func_05DFA8(void *key);
extern int func_05D8C8(void *key);

int func_05E6B0(void *key, int target)
{
    if (target == (int)(void *)func_05D100) {
        return func_05CA50(key);
    }
    if (target == (int)(void *)func_05E010) {
        return func_05DFA8(key);
    }
    if (target == (int)(void *)func_05D6C8) {
        return func_05D8C8(key);
    }
    return 0;
}
