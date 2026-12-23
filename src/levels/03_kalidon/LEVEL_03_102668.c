/* RAC5 role
 * Symbol: func_102668
 * Name: GetAgentShotGroup
 * Kind: inferred
 * Subsystem: Particles / Groups
 * Confidence: medium
 * Behavior: Returns the number of the particle group for the given texture
 *   and render word. The layer bits of the word are set to fixed values, the
 *   rest of the key is constant, and the group is created when it does not
 *   exist yet.
 * Evidence: func_096578 fills the group key with a record size of 72 bytes
 *   and two callback addresses, and func_096750 searches the group table for
 *   the key and returns the index. Every caller stores the result as a group
 *   number, for example the level setup of the Agents of Doom at
 *   LEVEL_01:0x13D228.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x102668; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x102668 */
extern char D_00101A50[];
extern char D_001017F0[];
extern void func_096578(void *out, unsigned int mode, const void *data,
                        int size, int first, int second, const void *extra);
extern int func_096750(void *out);

int func_102668(unsigned int value) {
    char local[16];
    unsigned int mode = (value & 0xFFFFFFC3u) | 4u;
    mode &= 0xFFFFFFFCu;
    func_096578(local, mode | 1u, D_00101A50, 72, 0, -1, D_001017F0);
    return func_096750(local);
}
