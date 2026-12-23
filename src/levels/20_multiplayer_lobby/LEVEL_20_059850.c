/* RAC5 role
 * Symbol: func_059850
 * Name: SetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Changes the update callback of an object whose callback was
 *   replaced by a status effect. The given callback is compared with those of
 *   the three effects; when it is one of them, the new callback goes to the
 *   place where that effect saved the old one. Otherwise nothing happens.
 * Evidence: func_0588C8 is the update callback of a burning object, and
 *   func_058AC8 stores the value in its table entry. func_058288 and
 *   func_059140 stand for two more effects with func_057B60 and func_0590F8.
 *   Which effects those are is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x059850; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x059850 */
extern void func_058288(void *object);
extern void func_059140(void *object);
extern void func_0588C8(void *object);
extern void func_057B60(void *object, int value);
extern void func_0590F8(void *object, int value);
extern void func_058AC8(void *object, int value);

void func_059850(void *object, int value, int target)
{
    if (target == (int)(void *)func_058288) {
        func_057B60(object, value);
    } else if (target == (int)(void *)func_059140) {
        func_0590F8(object, value);
    } else if (target == (int)(void *)func_0588C8) {
        func_058AC8(object, value);
    }
}
