/* RAC5 role
 * Symbol: func_0597E8
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of the three effects; when it is one
 *   of them, the callback that the effect saved for this object is returned,
 *   otherwise 0.
 * Evidence: func_0588C8 is the update callback of a burning object, and
 *   func_058B10 returns the saved word of its table entry. func_058288 and
 *   func_059140 stand for two more effects with func_057BD8 and func_0590D8.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0597E8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0597E8 */
extern void func_058288(void *object);
extern void func_059140(void *object);
extern void func_0588C8(void *object);
extern int func_057BD8(void *key);
extern int func_0590D8(void *key);
extern int func_058B10(void *key);

int func_0597E8(void *key, int target)
{
    if (target == (int)(void *)func_058288) {
        return func_057BD8(key);
    }
    if (target == (int)(void *)func_059140) {
        return func_0590D8(key);
    }
    if (target == (int)(void *)func_0588C8) {
        return func_058B10(key);
    }
    return 0;
}
