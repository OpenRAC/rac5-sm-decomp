/* RAC5 role
 * Symbol: func_06A590
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of the three effects; when it is one
 *   of them, the callback that the effect saved for this object is returned,
 *   otherwise 0.
 * Evidence: func_066138 is the update callback of a burning object, and
 *   func_066380 returns the saved word of its table entry. func_065990 and
 *   func_069EE8 stand for two more effects with func_0652E0 and func_069E80.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x06A590; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x06A590 */
extern void func_065990(void *object);
extern void func_069EE8(void *object);
extern void func_066138(void *object);
extern int func_0652E0(void *key);
extern int func_069E80(void *key);
extern int func_066380(void *key);

int func_06A590(void *key, int target)
{
    if (target == (int)(void *)func_065990) {
        return func_0652E0(key);
    }
    if (target == (int)(void *)func_069EE8) {
        return func_069E80(key);
    }
    if (target == (int)(void *)func_066138) {
        return func_066380(key);
    }
    return 0;
}
