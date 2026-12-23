/* RAC5 role
 * Symbol: func_126950
 * Name: GetCurvedShotGroup
 * Kind: descriptive
 * Subsystem: Particles / Curved shots
 * Confidence: medium
 * Behavior: Returns the number of the particle group for curved shots with
 *   the given texture and render word. The group is created when it does not
 *   exist yet.
 * Evidence: func_07A808 fills the group key with the two callbacks
 *   func_126280 and func_125EF0 and a record size of 0x38 bytes, and
 *   func_07A9E0 searches the group table for the key or creates the group.
 *   func_125EF0 moves the particles of a group along their curves.
 *   LEVEL_15:0x127328 stores the result for three kinds of shots.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x126950, LEVEL_21.REL + 0x126950; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x126950 */
extern int func_126280(void *vertices, int capacity, void *list, void *context);
extern void func_125EF0(void *group);
extern void func_07A808(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_07A9E0(void *context);

int func_126950(void *arg)
{
    char context[0x10];

    func_07A808(context, arg, func_126280, 0x38, 0, -1, func_125EF0);
    return func_07A9E0(context);
}
