/* RAC5 role
 * Symbol: func_175200
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_1DFDA0 and starts a preset
 *   with func_173DC0. In every case it calls func_175190 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_1DFDA0 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_175190
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x175200; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x175200 */
extern void func_1DFDA0(char *a0);
extern void func_173DC0(char *a0, int a1, int a2);
extern void func_175190(char *a0, int a1, int a2);

int func_175200(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_1DFDA0(a0);
        func_173DC0(a0, 2, 0);
    }
    func_175190(a0, a1, a3);
    return 1;
}
