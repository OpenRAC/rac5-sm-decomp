/* RAC5 role
 * Symbol: func_0FA730
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_0930A0 fills the description of a group with the key, the
 *   draw callback func_0FA050, a record size of 20 bytes and the update
 *   callback func_0F9F70, and func_093278 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0FA730; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0FA730 */
extern int func_0FA050(void *vertices, int capacity, void *list, void *context);
extern void func_0F9F70(void *group);
extern void func_0930A0(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_093278(void *context);

int func_0FA730(void *arg)
{
    char context[0x10];

    func_0930A0(context, arg, func_0FA050, 0x14, 0, -1, func_0F9F70);
    return func_093278(context);
}
