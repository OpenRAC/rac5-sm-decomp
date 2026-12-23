/* RAC5 role
 * Symbol: func_109F80
 * Name: GetAgentShotGroup
 * Kind: inferred
 * Subsystem: Particles / Groups
 * Confidence: medium
 * Behavior: Returns the number of the particle group for the given texture
 *   and render word. The layer bits of the word are set to fixed values, the
 *   rest of the key is constant, and the group is created when it does not
 *   exist yet.
 * Evidence: func_09D018 fills the group key with a record size of 72 bytes
 *   and two callback addresses, and func_09D1F0 searches the group table for
 *   the key and returns the index. Every caller stores the result as a group
 *   number, for example the level setup of the Agents of Doom at
 *   LEVEL_01:0x13D228.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x109F80; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x109F80 */
extern char D_00109368[];
extern char D_00109108[];
extern void func_09D018(void *out, unsigned int mode, const void *data,
                        int size, int first, int second, const void *extra);
extern int func_09D1F0(void *out);

int func_109F80(unsigned int value) {
    char local[16];
    unsigned int mode = (value & 0xFFFFFFC3u) | 4u;
    mode &= 0xFFFFFFFCu;
    func_09D018(local, mode | 1u, D_00109368, 72, 0, -1, D_00109108);
    return func_09D1F0(local);
}
