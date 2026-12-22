/* RAC5 role
 * Symbol: func_1607F0
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_1CAC80 and starts a preset
 *   with func_15FB48. In every case it calls func_160780 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_1CAC80 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_160780
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1607F0; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1607F0 */
extern void func_1CAC80(char *a0);
extern void func_15FB48(char *a0, int a1, int a2);
extern void func_160780(char *a0, int a1, int a2);

int func_1607F0(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_1CAC80(a0);
        func_15FB48(a0, 2, 0);
    }
    func_160780(a0, a1, a3);
    return 1;
}
