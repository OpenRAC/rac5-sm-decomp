/* RAC5 role
 * Symbol: func_12B9E0
 * Name: ReleaseSwarmActor
 * Kind: descriptive
 * Subsystem: Weapons / Agents of Doom
 * Confidence: medium
 * Behavior: Lets an agent go on after the state that held it. It clears a
 *   flag of the object. An agent whose record byte at 0xED is set is forced
 *   into mode 14. Otherwise the given matrix, if any, is stored in its record
 *   as the frame of its owner, and the agent is forced into the mode that fits
 *   its situation.
 * Evidence: func_12B9D0 reads the record byte, func_1149B0 copies a matrix,
 *   func_12BA88 chooses a mode and func_12BCF8 sets it, the last argument 1
 *   also when it is the current one. LEVEL_01:0x13F9A8, the end of the swarm
 *   effect, calls it for each object. The meaning of the record byte is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x12B9E0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x12B9E0 */
extern int func_12B9D0(char *);
extern void func_12BCF8(char *, int, int);
extern void func_1149B0(void *, void *);
extern int func_12BA88(char *);

void func_12B9E0(char *a0, int a1)
{
    int *flags;
    int v;
    char *sub;

    int mask = -0x21;

    flags = (int *)(a0 + 0x64);
    *flags = *flags & mask;
    v = func_12B9D0(a0);
    if (v != 0) {
        func_12BCF8(a0, 0xE, 1);
    } else {
        sub = *(char **)(a0 + 0x58);
        *(int *)(sub + 0x74) = a1;
        if (a1 != 0) {
            ((void (*)())func_1149B0)(sub + 0x78, a1);
        }
        v = func_12BA88(a0);
        func_12BCF8(a0, v & 0xFF, 1);
    }
}
