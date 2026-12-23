/* RAC5 role
 * Symbol: func_069CC8
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of the three effects; when it is one
 *   of them, the callback that the effect saved for this object is returned,
 *   otherwise 0.
 * Evidence: func_065988 is the update callback of a burning object, and
 *   func_065BD0 returns the saved word of its table entry. func_0651E0 and
 *   func_069620 stand for two more effects with func_064B30 and func_0695B8.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x069CC8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x069CC8 */
extern void func_0651E0(void *object);
extern void func_069620(void *object);
extern void func_065988(void *object);
extern int func_064B30(void *key);
extern int func_0695B8(void *key);
extern int func_065BD0(void *key);

int func_069CC8(void *key, int target)
{
    if (target == (int)(void *)func_0651E0) {
        return func_064B30(key);
    }
    if (target == (int)(void *)func_069620) {
        return func_0695B8(key);
    }
    if (target == (int)(void *)func_065988) {
        return func_065BD0(key);
    }
    return 0;
}
