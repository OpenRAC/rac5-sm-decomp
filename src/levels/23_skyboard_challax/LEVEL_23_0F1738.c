/* RAC5 role
 * Symbol: func_0F1738
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_08C368 fills the description of a group with the key, the
 *   draw callback func_0F1058, a record size of 20 bytes and the update
 *   callback func_0F0F78, and func_08C540 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0F1738; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0F1738 */
extern int func_0F1058(void *vertices, int capacity, void *list, void *context);
extern void func_0F0F78(void *group);
extern void func_08C368(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_08C540(void *context);

int func_0F1738(void *arg)
{
    char context[0x10];

    func_08C368(context, arg, func_0F1058, 0x14, 0, -1, func_0F0F78);
    return func_08C540(context);
}
