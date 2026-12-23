/* RAC5 role
 * Symbol: func_079608
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_0743F8, func_078F00 and func_075400 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_078F68 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x079608; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x079608 */
extern void func_074AA8(void *object);
extern void func_078F68(void *object);
extern void func_075200(void);
extern int func_0743F8(void *key);
extern int func_078F00(void *key);
extern int func_075400(void *key);

int func_079608(void *key, int target)
{
    if (target == (int)(void *)func_074AA8)
        return func_0743F8(key);
    if (target == (int)(void *)func_078F68)
        return func_078F00(key);
    if (target == (int)(void *)func_075200)
        return func_075400(key);
    return 0;
}
