/* RAC5 role
 * Symbol: func_10A298
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_09E868 fills the description of a group with the key, the
 *   draw callback func_109BB8, a record size of 20 bytes and the update
 *   callback func_109AD8, and func_09EA40 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x10A298; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x10A298 */
extern int func_109BB8(void *vertices, int capacity, void *list, void *context);
extern void func_109AD8(void *group);
extern void func_09E868(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_09EA40(void *context);

int func_10A298(void *arg)
{
    char context[0x10];

    func_09E868(context, arg, func_109BB8, 0x14, 0, -1, func_109AD8);
    return func_09EA40(context);
}
