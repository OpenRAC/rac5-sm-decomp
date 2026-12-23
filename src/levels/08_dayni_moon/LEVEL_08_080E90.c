/* RAC5 role
 * Symbol: func_080E90
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_07B510, func_080788 and func_07C518 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_0807F0 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x080E90; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x080E90 */
extern void func_07BBC0(void *object);
extern void func_0807F0(void *object);
extern void func_07C318(void);
extern int func_07B510(void *key);
extern int func_080788(void *key);
extern int func_07C518(void *key);

int func_080E90(void *key, int target)
{
    if (target == (int)(void *)func_07BBC0) {
        return func_07B510(key);
    }
    if (target == (int)(void *)func_0807F0) {
        return func_080788(key);
    }
    if (target == (int)(void *)func_07C318) {
        return func_07C518(key);
    }
    return 0;
}
