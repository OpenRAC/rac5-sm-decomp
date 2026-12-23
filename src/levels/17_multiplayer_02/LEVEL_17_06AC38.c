/* RAC5 role
 * Symbol: func_06AC38
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of the three effects; when it is one
 *   of them, the callback that the effect saved for this object is returned,
 *   otherwise 0.
 * Evidence: func_0668F8 is the update callback of a burning object, and
 *   func_066B40 returns the saved word of its table entry. func_066150 and
 *   func_06A590 stand for two more effects with func_065AA0 and func_06A528.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x06AC38; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x06AC38 */
extern void func_066150(void *object);
extern void func_06A590(void *object);
extern void func_0668F8(void *object);
extern int func_065AA0(void *key);
extern int func_06A528(void *key);
extern int func_066B40(void *key);

int func_06AC38(void *key, int target)
{
    if (target == (int)(void *)func_066150) {
        return func_065AA0(key);
    }
    if (target == (int)(void *)func_06A590) {
        return func_06A528(key);
    }
    if (target == (int)(void *)func_0668F8) {
        return func_066B40(key);
    }
    return 0;
}
