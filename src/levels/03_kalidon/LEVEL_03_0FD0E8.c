/* RAC5 role
 * Symbol: func_0FD0E8
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_096578 fills the description of a group with the key, the
 *   draw callback func_0FCA08, a record size of 20 bytes and the update
 *   callback func_0FC928, and func_096750 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0FD0E8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0FD0E8 */
extern int func_0FCA08(void *vertices, int capacity, void *list, void *context);
extern void func_0FC928(void *group);
extern void func_096578(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_096750(void *context);

int func_0FD0E8(void *arg)
{
    char context[0x10];

    func_096578(context, arg, func_0FCA08, 0x14, 0, -1, func_0FC928);
    return func_096750(context);
}
