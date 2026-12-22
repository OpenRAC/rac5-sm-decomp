/* RAC5 role
 * Symbol: func_15A7F8
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_1DB488 and starts a preset
 *   with func_1593B8. In every case it calls func_15A788 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_1DB488 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_15A788
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x15A7F8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x15A7F8 */
extern void func_1DB488(char *a0);
extern void func_1593B8(char *a0, int a1, int a2);
extern void func_15A788(char *a0, int a1, int a2);

int func_15A7F8(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_1DB488(a0);
        func_1593B8(a0, 2, 0);
    }
    func_15A788(a0, a1, a3);
    return 1;
}
