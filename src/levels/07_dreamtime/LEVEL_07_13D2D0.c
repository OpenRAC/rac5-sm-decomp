/* RAC5 role
 * Symbol: func_13D2D0
 * Name: ReleaseSwarmActor
 * Kind: descriptive
 * Subsystem: Weapons / Agents of Doom
 * Confidence: medium
 * Behavior: Lets an agent go on after the state that held it. It clears a
 *   flag of the object. An agent whose record byte at 0xED is set is forced
 *   into mode 14. Otherwise the given matrix, if any, is stored in its record
 *   as the frame of its owner, and the agent is forced into the mode that fits
 *   its situation.
 * Evidence: func_13D2C0 reads the record byte, func_126F70 copies a matrix,
 *   func_13D378 chooses a mode and func_13D5E8 sets it, the last argument 1
 *   also when it is the current one. LEVEL_01:0x13F9A8, the end of the swarm
 *   effect, calls it for each object. The meaning of the record byte is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x13D2D0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x13D2D0 */
extern int func_13D2C0(char *);
extern void func_13D5E8(char *, int, int);
extern void func_126F70(void *, void *);
extern int func_13D378(char *);

void func_13D2D0(char *a0, int a1)
{
    int *flags;
    int v;
    char *sub;

    int mask = -0x21;

    flags = (int *)(a0 + 0x64);
    *flags = *flags & mask;
    v = func_13D2C0(a0);
    if (v != 0) {
        func_13D5E8(a0, 0xE, 1);
    } else {
        sub = *(char **)(a0 + 0x58);
        *(int *)(sub + 0x74) = a1;
        if (a1 != 0) {
            ((void (*)())func_126F70)(sub + 0x78, a1);
        }
        v = func_13D378(a0);
        func_13D5E8(a0, v & 0xFF, 1);
    }
}
