/* RAC5 role
 * Symbol: func_15D910
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_1D6E48 and starts a preset
 *   with func_15CC68. In every case it calls func_15D8A0 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_1D6E48 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_15D8A0
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x15D910; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x15D910 */
extern void func_1D6E48(char *a0);
extern void func_15CC68(char *a0, int a1, int a2);
extern void func_15D8A0(char *a0, int a1, int a2);

int func_15D910(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_1D6E48(a0);
        func_15CC68(a0, 2, 0);
    }
    func_15D8A0(a0, a1, a3);
    return 1;
}
