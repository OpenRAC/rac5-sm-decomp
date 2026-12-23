/* RAC5 role
 * Symbol: func_079CA8
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_074A98, func_0795A0 and func_075AA0 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_079608 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x079CA8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x079CA8 */
extern void func_075148(void *object);
extern void func_079608(void *object);
extern void func_0758A0(void);
extern int func_074A98(void *key);
extern int func_0795A0(void *key);
extern int func_075AA0(void *key);

int func_079CA8(void *key, int target)
{
    if (target == (int)(void *)func_075148) {
        return func_074A98(key);
    }
    if (target == (int)(void *)func_079608) {
        return func_0795A0(key);
    }
    if (target == (int)(void *)func_0758A0) {
        return func_075AA0(key);
    }
    return 0;
}
