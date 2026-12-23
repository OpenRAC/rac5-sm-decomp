/* RAC5 role
 * Symbol: func_0E1E40
 * Name: GetEnvelopeSpriteGroup
 * Kind: descriptive
 * Subsystem: Particles / Envelope sprites
 * Confidence: high
 * Behavior: Returns the number of the particle group for sprites with an
 *   envelope that has the given key. The group is created at the first use.
 * Evidence: func_087718 fills the description of a group with the key, the
 *   draw callback func_0E1760, a record size of 20 bytes and the update
 *   callback func_0E1680, and func_0878F0 finds or creates the group.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0E1E40; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0E1E40 */
extern int func_0E1760(void *vertices, int capacity, void *list, void *context);
extern void func_0E1680(void *group);
extern void func_087718(void *context, void *arg, int (*callback)(void *vertices, int capacity, void *list, void *context), int size,
                        int flags, int limit, void (*finish)(void *group));
extern int func_0878F0(void *context);

int func_0E1E40(void *arg)
{
    char context[0x10];

    func_087718(context, arg, func_0E1760, 0x14, 0, -1, func_0E1680);
    return func_0878F0(context);
}
