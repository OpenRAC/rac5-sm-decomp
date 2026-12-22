/* RAC5 role
 * Symbol: func_138680
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_183B88 and starts a preset
 *   with func_1378F0. In every case it calls func_138600 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_183B88 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_138600
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x138680; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x138680 */
extern void func_183B88(char *a0);
extern void func_1378F0(char *a0, int a1, int a2);
extern void func_138600(char *a0, int a1, int a2);

int func_138680(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_183B88(a0);
        func_1378F0(a0, 2, 0);
    }
    func_138600(a0, a1, a3);
    return 1;
}
