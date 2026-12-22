/* RAC5 role
 * Symbol: func_152DC8
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_1B11A0 and starts a preset
 *   with func_151988. In every case it calls func_152D58 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_1B11A0 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_152D58
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x152DC8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x152DC8 */
extern void func_1B11A0(char *a0);
extern void func_151988(char *a0, int a1, int a2);
extern void func_152D58(char *a0, int a1, int a2);

int func_152DC8(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_1B11A0(a0);
        func_151988(a0, 2, 0);
    }
    func_152D58(a0, a1, a3);
    return 1;
}
