/* RAC5 role
 * Symbol: func_06ACA0
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Changes the update callback of an object whose callback was
 *   replaced by a status effect. The given callback is compared with those of
 *   the three effects; when it is one of them, the new callback goes to the
 *   place where that effect saved the old one. Otherwise nothing happens.
 * Evidence: func_0668F8 is the update callback of a burning object, and
 *   func_066AF8 stores the value in its table entry. func_066150 and
 *   func_06A590 stand for two more effects with func_065A28 and func_06A548.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x06ACA0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x06ACA0 */
extern void func_066150(void *object);
extern void func_06A590(void *object);
extern void func_0668F8(void *object);
extern void func_065A28(void *object, int value);
extern void func_06A548(void *object, int value);
extern void func_066AF8(void *object, int value);

void func_06ACA0(void *object, int value, int target)
{
    if (target == (int)(void *)func_066150) {
        func_065A28(object, value);
    } else if (target == (int)(void *)func_06A590) {
        func_06A548(object, value);
    } else if (target == (int)(void *)func_0668F8) {
        func_066AF8(object, value);
    }
}
