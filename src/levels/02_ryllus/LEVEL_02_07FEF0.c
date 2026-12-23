/* RAC5 role
 * Symbol: func_07FEF0
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_07ACE0, func_07F7E8 and func_07BCE8 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_07F850 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x07FEF0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x07FEF0 */
extern void func_07B390(void *object);
extern void func_07F850(void *object);
extern void func_07BAE8(void);
extern int func_07ACE0(void *key);
extern int func_07F7E8(void *key);
extern int func_07BCE8(void *key);

int func_07FEF0(void *key, int target)
{
    if (target == (int)(void *)func_07B390) {
        return func_07ACE0(key);
    }
    if (target == (int)(void *)func_07F850) {
        return func_07F7E8(key);
    }
    if (target == (int)(void *)func_07BAE8) {
        return func_07BCE8(key);
    }
    return 0;
}
