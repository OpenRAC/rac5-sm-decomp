/* RAC5 role
 * Symbol: func_06A5F8
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Changes the update callback of an object whose callback was
 *   replaced by a status effect. The given callback is compared with those of
 *   the three effects; when it is one of them, the new callback goes to the
 *   place where that effect saved the old one. Otherwise nothing happens.
 * Evidence: func_066138 is the update callback of a burning object, and
 *   func_066338 stores the value in its table entry. func_065990 and
 *   func_069EE8 stand for two more effects with func_065268 and func_069EA0.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x06A5F8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x06A5F8 */
extern void func_065990(void *object);
extern void func_069EE8(void *object);
extern void func_066138(void *object);
extern void func_065268(void *object, int value);
extern void func_069EA0(void *object, int value);
extern void func_066338(void *object, int value);

void func_06A5F8(void *object, int value, int target)
{
    if (target == (int)(void *)func_065990) {
        func_065268(object, value);
    } else if (target == (int)(void *)func_069EE8) {
        func_069EA0(object, value);
    } else if (target == (int)(void *)func_066138) {
        func_066338(object, value);
    }
}
