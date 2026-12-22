/* RAC5 role
 * Symbol: func_159370
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_1CEB10 and starts a preset
 *   with func_1586C8. In every case it calls func_159300 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_1CEB10 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_159300
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x159370; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x159370 */
extern void func_1CEB10(char *a0);
extern void func_1586C8(char *a0, int a1, int a2);
extern void func_159300(char *a0, int a1, int a2);

int func_159370(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_1CEB10(a0);
        func_1586C8(a0, 2, 0);
    }
    func_159300(a0, a1, a3);
    return 1;
}
