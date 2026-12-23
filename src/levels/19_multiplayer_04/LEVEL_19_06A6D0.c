/* RAC5 role
 * Symbol: func_06A6D0
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Changes the update callback of an object whose callback was
 *   replaced by a status effect. The given callback is compared with those of
 *   the three effects; when it is one of them, the new callback goes to the
 *   place where that effect saved the old one. Otherwise nothing happens.
 * Evidence: func_066328 is the update callback of a burning object, and
 *   func_066528 stores the value in its table entry. func_065B80 and
 *   func_069FC0 stand for two more effects with func_065458 and func_069F78.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x06A6D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x06A6D0 */
extern void func_065B80(void *object);
extern void func_069FC0(void *object);
extern void func_066328(void *object);
extern void func_065458(void *object, int value);
extern void func_069F78(void *object, int value);
extern void func_066528(void *object, int value);

void func_06A6D0(void *object, int value, int target)
{
    if (target == (int)(void *)func_065B80) {
        func_065458(object, value);
    } else if (target == (int)(void *)func_069FC0) {
        func_069F78(object, value);
    } else if (target == (int)(void *)func_066328) {
        func_066528(object, value);
    }
}
