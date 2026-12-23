/* RAC5 role
 * Symbol: func_069D30
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Changes the update callback of an object whose callback was
 *   replaced by a status effect. The given callback is compared with those of
 *   the three effects; when it is one of them, the new callback goes to the
 *   place where that effect saved the old one. Otherwise nothing happens.
 * Evidence: func_065988 is the update callback of a burning object, and
 *   func_065B88 stores the value in its table entry. func_0651E0 and
 *   func_069620 stand for two more effects with func_064AB8 and func_0695D8.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x069D30; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x069D30 */
extern void func_0651E0(void *object);
extern void func_069620(void *object);
extern void func_065988(void *object);
extern void func_064AB8(void *object, int value);
extern void func_0695D8(void *object, int value);
extern void func_065B88(void *object, int value);

void func_069D30(void *object, int value, int target)
{
    if (target == (int)(void *)func_0651E0) {
        func_064AB8(object, value);
    } else if (target == (int)(void *)func_069620) {
        func_0695D8(object, value);
    } else if (target == (int)(void *)func_065988) {
        func_065B88(object, value);
    }
}
