/* RAC5 role
 * Symbol: func_105D88
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_099A40 fills the description of a group with the key, the
 *   draw callback func_1056A8, a record size of 20 bytes and the update
 *   callback func_1055C8, and func_099C18 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x105D88; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x105D88 */
extern int func_1056A8(void *vertices, int capacity, void *list, void *context);
extern void func_1055C8(void *group);
extern void func_099A40(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_099C18(void *context);

int func_105D88(void *arg)
{
    char context[0x10];

    func_099A40(context, arg, func_1056A8, 0x14, 0, -1, func_1055C8);
    return func_099C18(context);
}
