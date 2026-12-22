/* RAC5 role
 * Symbol: func_154FF0
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_1BA090 and starts a preset
 *   with func_153B70. In every case it calls func_154F80 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_1BA090 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_154F80
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x154FF0; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x154FF0 */
extern void func_1BA090(char *a0);
extern void func_153B70(char *a0, int a1, int a2);
extern void func_154F80(char *a0, int a1, int a2);

int func_154FF0(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_1BA090(a0);
        func_153B70(a0, 2, 0);
    }
    func_154F80(a0, a1, a3);
    return 1;
}
