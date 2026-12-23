/* RAC5 role
 * Symbol: func_0FA990
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_094040 fills the description of a group with the key, the
 *   draw callback func_0FA2B0, a record size of 20 bytes and the update
 *   callback func_0FA1D0, and func_094218 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0FA990; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0FA990 */
extern int func_0FA2B0(void *vertices, int capacity, void *list, void *context);
extern void func_0FA1D0(void *group);
extern void func_094040(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_094218(void *context);

int func_0FA990(void *arg)
{
    char context[0x10];

    func_094040(context, arg, func_0FA2B0, 0x14, 0, -1, func_0FA1D0);
    return func_094218(context);
}
