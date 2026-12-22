/* RAC5 role
 * Symbol: func_139370
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_1801E8 and starts a preset
 *   with func_1385E0. In every case it calls func_1392F0 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_1801E8 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_1392F0
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x139370; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x139370 */
extern void func_1801E8(char *a0);
extern void func_1385E0(char *a0, int a1, int a2);
extern void func_1392F0(char *a0, int a1, int a2);

int func_139370(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_1801E8(a0);
        func_1385E0(a0, 2, 0);
    }
    func_1392F0(a0, a1, a3);
    return 1;
}
