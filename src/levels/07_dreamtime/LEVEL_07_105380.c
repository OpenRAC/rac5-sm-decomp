/* RAC5 role
 * Symbol: func_105380
 * Name: GetAgentShotGroup
 * Kind: inferred
 * Subsystem: Particles / Groups
 * Confidence: medium
 * Behavior: Returns the number of the particle group for the given texture
 *   and render word. The layer bits of the word are set to fixed values, the
 *   rest of the key is constant, and the group is created when it does not
 *   exist yet.
 * Evidence: func_0987D0 fills the group key with a record size of 72 bytes
 *   and two callback addresses, and func_0989A8 searches the group table for
 *   the key and returns the index. Every caller stores the result as a group
 *   number, for example the level setup of the Agents of Doom at
 *   LEVEL_01:0x13D228.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x105380; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x105380 */
extern char D_00104768[];
extern char D_00104508[];
extern void func_0987D0(void *out, unsigned int mode, const void *data,
                        int size, int first, int second, const void *extra);
extern int func_0989A8(void *out);

int func_105380(unsigned int value) {
    char local[16];
    unsigned int mode = (value & 0xFFFFFFC3u) | 4u;
    mode &= 0xFFFFFFFCu;
    func_0987D0(local, mode | 1u, D_00104768, 72, 0, -1, D_00104508);
    return func_0989A8(local);
}
