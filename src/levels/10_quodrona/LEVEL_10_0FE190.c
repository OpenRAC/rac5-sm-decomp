/* RAC5 role
 * Symbol: func_0FE190
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_096CB8 fills the description of a group with the key, the
 *   draw callback func_0FDAB0, a record size of 20 bytes and the update
 *   callback func_0FD9D0, and func_096E90 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0FE190; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0FE190 */
extern int func_0FDAB0(void *vertices, int capacity, void *list, void *context);
extern void func_0FD9D0(void *group);
extern void func_096CB8(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_096E90(void *context);

int func_0FE190(void *arg)
{
    char context[0x10];

    func_096CB8(context, arg, func_0FDAB0, 0x14, 0, -1, func_0FD9D0);
    return func_096E90(context);
}
