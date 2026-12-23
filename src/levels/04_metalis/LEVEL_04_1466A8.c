/* RAC5 role
 * Symbol: func_1466A8
 * Name: ReleaseSwarmActor
 * Kind: descriptive
 * Subsystem: Weapons / Agents of Doom
 * Confidence: medium
 * Behavior: Lets an agent go on after the state that held it. It clears a
 *   flag of the object. An agent whose record byte at 0xED is set is forced
 *   into mode 14. Otherwise the given matrix, if any, is stored in its record
 *   as the frame of its owner, and the agent is forced into the mode that fits
 *   its situation.
 * Evidence: func_146698 reads the record byte, func_12FA10 copies a matrix,
 *   func_146750 chooses a mode and func_1469C0 sets it, the last argument 1
 *   also when it is the current one. LEVEL_01:0x13F9A8, the end of the swarm
 *   effect, calls it for each object. The meaning of the record byte is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1466A8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1466A8 */
extern int func_146698(char *);
extern void func_1469C0(char *, int, int);
extern void func_12FA10(void *, void *);
extern int func_146750(char *);

void func_1466A8(char *a0, int a1)
{
    int *flags;
    int v;
    char *sub;

    int mask = -0x21;

    flags = (int *)(a0 + 0x64);
    *flags = *flags & mask;
    v = func_146698(a0);
    if (v != 0) {
        func_1469C0(a0, 0xE, 1);
    } else {
        sub = *(char **)(a0 + 0x58);
        *(int *)(sub + 0x74) = a1;
        if (a1 != 0) {
            ((void (*)())func_12FA10)(sub + 0x78, a1);
        }
        v = func_146750(a0);
        func_1469C0(a0, v & 0xFF, 1);
    }
}
