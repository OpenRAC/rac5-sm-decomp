/* RAC5 role
 * Symbol: func_0FE850
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_096948 fills the description of a group with the key, the
 *   draw callback func_0FE170, a record size of 20 bytes and the update
 *   callback func_0FE090, and func_096B20 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0FE850; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0FE850 */
extern int func_0FE170(void *vertices, int capacity, void *list, void *context);
extern void func_0FE090(void *group);
extern void func_096948(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_096B20(void *context);

int func_0FE850(void *arg)
{
    char context[0x10];

    func_096948(context, arg, func_0FE170, 0x14, 0, -1, func_0FE090);
    return func_096B20(context);
}
