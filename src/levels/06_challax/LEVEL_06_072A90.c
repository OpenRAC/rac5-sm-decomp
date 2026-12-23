/* RAC5 role
 * Symbol: func_072A90
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_0702C8, func_072388 and func_0712A8 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_0723F0 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x072A90; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x072A90 */
extern void func_070978(void *object);
extern void func_0723F0(void *object);
extern void func_0710A8(void);
extern int func_0702C8(void *key);
extern int func_072388(void *key);
extern int func_0712A8(void *key);

int func_072A90(void *key, int target)
{
    if (target == (int)(void *)func_070978) {
        return func_0702C8(key);
    }
    if (target == (int)(void *)func_0723F0) {
        return func_072388(key);
    }
    if (target == (int)(void *)func_0710A8) {
        return func_0712A8(key);
    }
    return 0;
}
