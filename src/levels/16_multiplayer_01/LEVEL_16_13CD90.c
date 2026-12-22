/* RAC5 role
 * Symbol: func_13CD90
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_183550 and starts a preset
 *   with func_13C000. In every case it calls func_13CD10 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_183550 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_13CD10
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x13CD90; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x13CD90 */
extern void func_183550(char *a0);
extern void func_13C000(char *a0, int a1, int a2);
extern void func_13CD10(char *a0, int a1, int a2);

int func_13CD90(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_183550(a0);
        func_13C000(a0, 2, 0);
    }
    func_13CD10(a0, a1, a3);
    return 1;
}
