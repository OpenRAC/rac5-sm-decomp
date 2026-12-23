/* RAC5 role
 * Symbol: func_112D80
 * Name: GetAgentShotGroup
 * Kind: inferred
 * Subsystem: Particles / Groups
 * Confidence: medium
 * Behavior: Returns the number of the particle group for the given texture
 *   and render word. The layer bits of the word are set to fixed values, the
 *   rest of the key is constant, and the group is created when it does not
 *   exist yet.
 * Evidence: func_09E868 fills the group key with a record size of 72 bytes
 *   and two callback addresses, and func_09EA40 searches the group table for
 *   the key and returns the index. Every caller stores the result as a group
 *   number, for example the level setup of the Agents of Doom at
 *   LEVEL_01:0x13D228.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x112D80; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x112D80 */
extern char D_00112168[];
extern char D_00111F08[];
extern void func_09E868(void *out, unsigned int mode, const void *data,
                        int size, int first, int second, const void *extra);
extern int func_09EA40(void *out);

int func_112D80(unsigned int value) {
    char local[16];
    unsigned int mode = (value & 0xFFFFFFC3u) | 4u;
    mode &= 0xFFFFFFFCu;
    func_09E868(local, mode | 1u, D_00112168, 72, 0, -1, D_00111F08);
    return func_09EA40(local);
}
