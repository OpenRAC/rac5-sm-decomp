/* RAC5 role
 * Symbol: func_06BFC8
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_069C88, func_06B8C0 and func_06AC68 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_06B928 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x06BFC8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x06BFC8 */
extern void func_06A338(void *object);
extern void func_06B928(void *object);
extern void func_06AA68(void);
extern int func_069C88(void *key);
extern int func_06B8C0(void *key);
extern int func_06AC68(void *key);

int func_06BFC8(void *key, int target)
{
    if (target == (int)(void *)func_06A338) {
        return func_069C88(key);
    }
    if (target == (int)(void *)func_06B928) {
        return func_06B8C0(key);
    }
    if (target == (int)(void *)func_06AA68) {
        return func_06AC68(key);
    }
    return 0;
}
