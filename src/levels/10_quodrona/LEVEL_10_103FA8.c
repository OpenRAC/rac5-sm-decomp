/* RAC5 role
 * Symbol: func_103FA8
 * Name: GetAgentShotGroup
 * Kind: inferred
 * Subsystem: Particles / Groups
 * Confidence: medium
 * Behavior: Returns the number of the particle group for the given texture
 *   and render word. The layer bits of the word are set to fixed values, the
 *   rest of the key is constant, and the group is created when it does not
 *   exist yet.
 * Evidence: func_096CB8 fills the group key with a record size of 72 bytes
 *   and two callback addresses, and func_096E90 searches the group table for
 *   the key and returns the index. Every caller stores the result as a group
 *   number, for example the level setup of the Agents of Doom at
 *   LEVEL_01:0x13D228.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x103FA8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x103FA8 */
extern char D_00103390[];
extern char D_00103130[];
extern void func_096CB8(void *out, unsigned int mode, const void *data,
                        int size, int first, int second, const void *extra);
extern int func_096E90(void *out);

int func_103FA8(unsigned int value) {
    char local[16];
    unsigned int mode = (value & 0xFFFFFFC3u) | 4u;
    mode &= 0xFFFFFFFCu;
    func_096CB8(local, mode | 1u, D_00103390, 72, 0, -1, D_00103130);
    return func_096E90(local);
}
