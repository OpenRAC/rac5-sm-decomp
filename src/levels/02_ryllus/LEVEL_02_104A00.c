/* RAC5 role
 * Symbol: func_104A00
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_09D018 fills the description of a group with the key, the
 *   draw callback func_104320, a record size of 20 bytes and the update
 *   callback func_104240, and func_09D1F0 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x104A00; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x104A00 */
extern int func_104320(void *vertices, int capacity, void *list, void *context);
extern void func_104240(void *group);
extern void func_09D018(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_09D1F0(void *context);

int func_104A00(void *arg)
{
    char context[0x10];

    func_09D018(context, arg, func_104320, 0x14, 0, -1, func_104240);
    return func_09D1F0(context);
}
