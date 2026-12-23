/* RAC5 role
 * Symbol: func_06A668
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of the three effects; when it is one
 *   of them, the callback that the effect saved for this object is returned,
 *   otherwise 0.
 * Evidence: func_066328 is the update callback of a burning object, and
 *   func_066570 returns the saved word of its table entry. func_065B80 and
 *   func_069FC0 stand for two more effects with func_0654D0 and func_069F58.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x06A668; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x06A668 */
extern void func_065B80(void *object);
extern void func_069FC0(void *object);
extern void func_066328(void *object);
extern int func_0654D0(void *key);
extern int func_069F58(void *key);
extern int func_066570(void *key);

int func_06A668(void *key, int target)
{
    if (target == (int)(void *)func_065B80) {
        return func_0654D0(key);
    }
    if (target == (int)(void *)func_069FC0) {
        return func_069F58(key);
    }
    if (target == (int)(void *)func_066328) {
        return func_066570(key);
    }
    return 0;
}
