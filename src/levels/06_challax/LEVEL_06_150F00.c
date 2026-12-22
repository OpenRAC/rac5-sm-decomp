/* RAC5 role
 * Symbol: func_150F00
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_1B70E8 and starts a preset
 *   with func_14FAC0. In every case it calls func_150E90 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_1B70E8 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_150E90
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x150F00; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x150F00 */
extern void func_1B70E8(char *a0);
extern void func_14FAC0(char *a0, int a1, int a2);
extern void func_150E90(char *a0, int a1, int a2);

int func_150F00(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_1B70E8(a0);
        func_14FAC0(a0, 2, 0);
    }
    func_150E90(a0, a1, a3);
    return 1;
}
