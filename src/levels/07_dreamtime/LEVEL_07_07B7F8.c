/* RAC5 role
 * Symbol: func_07B7F8
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_076610, func_07B0F0 and func_0775F0 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_07B158 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x07B7F8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x07B7F8 */
extern void func_076CC0(void *object);
extern void func_07B158(void *object);
extern void func_0773F0(void);
extern int func_076610(void *key);
extern int func_07B0F0(void *key);
extern int func_0775F0(void *key);

int func_07B7F8(void *key, int target)
{
    if (target == (int)(void *)func_076CC0) {
        return func_076610(key);
    }
    if (target == (int)(void *)func_07B158) {
        return func_07B0F0(key);
    }
    if (target == (int)(void *)func_0773F0) {
        return func_0775F0(key);
    }
    return 0;
}
