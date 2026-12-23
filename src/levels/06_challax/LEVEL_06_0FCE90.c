/* RAC5 role
 * Symbol: func_0FCE90
 * Name: GetAgentShotGroup
 * Kind: inferred
 * Subsystem: Particles / Groups
 * Confidence: medium
 * Behavior: Returns the number of the particle group for the given texture
 *   and render word. The layer bits of the word are set to fixed values, the
 *   rest of the key is constant, and the group is created when it does not
 *   exist yet.
 * Evidence: func_08F598 fills the group key with a record size of 72 bytes
 *   and two callback addresses, and func_08F770 searches the group table for
 *   the key and returns the index. Every caller stores the result as a group
 *   number, for example the level setup of the Agents of Doom at
 *   LEVEL_01:0x13D228.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0FCE90; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0FCE90 */
extern char D_000FC278[];
extern char D_000FC018[];
extern void func_08F598(void *out, unsigned int mode, const void *data,
                        int size, int first, int second, const void *extra);
extern int func_08F770(void *out);

int func_0FCE90(unsigned int value) {
    char local[16];
    unsigned int mode = (value & 0xFFFFFFC3u) | 4u;
    mode &= 0xFFFFFFFCu;
    func_08F598(local, mode | 1u, D_000FC278, 72, 0, -1, D_000FC018);
    return func_08F770(local);
}
