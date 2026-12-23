/* RAC5 role
 * Symbol: func_140610
 * Name: ReleaseSwarmActor
 * Kind: descriptive
 * Subsystem: Weapons / Agents of Doom
 * Confidence: medium
 * Behavior: Lets an agent go on after the state that held it. It clears a
 *   flag of the object. An agent whose record byte at 0xED is set is forced
 *   into mode 14. Otherwise the given matrix, if any, is stored in its record
 *   as the frame of its owner, and the agent is forced into the mode that fits
 *   its situation.
 * Evidence: func_140600 reads the record byte, func_129ED0 copies a matrix,
 *   func_1406B8 chooses a mode and func_140928 sets it, the last argument 1
 *   also when it is the current one. LEVEL_01:0x13F9A8, the end of the swarm
 *   effect, calls it for each object. The meaning of the record byte is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x140610; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x140610 */
extern int func_140600(char *);
extern void func_140928(char *, int, int);
extern void func_129ED0(void *, void *);
extern int func_1406B8(char *);

void func_140610(char *a0, int a1)
{
    int *flags;
    int v;
    char *sub;

    int mask = -0x21;

    flags = (int *)(a0 + 0x64);
    *flags = *flags & mask;
    v = func_140600(a0);
    if (v != 0) {
        func_140928(a0, 0xE, 1);
    } else {
        sub = *(char **)(a0 + 0x58);
        *(int *)(sub + 0x74) = a1;
        if (a1 != 0) {
            ((void (*)())func_129ED0)(sub + 0x78, a1);
        }
        v = func_1406B8(a0);
        func_140928(a0, v & 0xFF, 1);
    }
}
