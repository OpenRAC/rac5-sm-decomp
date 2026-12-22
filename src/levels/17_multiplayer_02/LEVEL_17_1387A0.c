/* RAC5 role
 * Symbol: func_1387A0
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_176B98 and starts a preset
 *   with func_137A10. In every case it calls func_138720 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_176B98 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_138720
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1387A0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1387A0 */
extern void func_176B98(char *a0);
extern void func_137A10(char *a0, int a1, int a2);
extern void func_138720(char *a0, int a1, int a2);

int func_1387A0(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_176B98(a0);
        func_137A10(a0, 2, 0);
    }
    func_138720(a0, a1, a3);
    return 1;
}
