/* RAC5 role
 * Symbol: func_0F7910
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_08F598 fills the description of a group with the key, the
 *   draw callback func_0F7230, a record size of 20 bytes and the update
 *   callback func_0F7150, and func_08F770 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0F7910; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0F7910 */
extern int func_0F7230(void *vertices, int capacity, void *list, void *context);
extern void func_0F7150(void *group);
extern void func_08F598(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_08F770(void *context);

int func_0F7910(void *arg)
{
    char context[0x10];

    func_08F598(context, arg, func_0F7230, 0x14, 0, -1, func_0F7150);
    return func_08F770(context);
}
