/* RAC5 role
 * Symbol: func_0708E0
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_06E118, func_0701D8 and func_06F0F8 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_070240 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0708E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0708E0 */
extern void func_06E7C8(void *object);
extern void func_070240(void *object);
extern void func_06EEF8(void);
extern int func_06E118(void *key);
extern int func_0701D8(void *key);
extern int func_06F0F8(void *key);

int func_0708E0(void *key, int target)
{
    if (target == (int)(void *)func_06E7C8) {
        return func_06E118(key);
    }
    if (target == (int)(void *)func_070240) {
        return func_0701D8(key);
    }
    if (target == (int)(void *)func_06EEF8) {
        return func_06F0F8(key);
    }
    return 0;
}
