/* RAC5 role
 * Symbol: func_171C98
 * Name: HandlePieceHit
 * Kind: inferred
 * Subsystem: Objects / Breakable
 * Confidence: medium
 * Behavior: Reacts to a hit of an object. When the third argument is 0 it
 *   plays the hit effects at the object with func_205670 and starts a preset
 *   with func_170FF0. In every case it calls func_171C28 with the object and
 *   two arguments, and returns 1.
 * Evidence: func_205670 plays a sound and creates three particles around the
 *   object. The names of the arguments are not known, and what func_171C28
 *   clears is not described here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x171C98; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x171C98 */
extern void func_205670(char *a0);
extern void func_170FF0(char *a0, int a1, int a2);
extern void func_171C28(char *a0, int a1, int a2);

int func_171C98(char *a0, int a1, int a2, int a3)
{
    if (a2 == 0) {
        func_205670(a0);
        func_170FF0(a0, 2, 0);
    }
    func_171C28(a0, a1, a3);
    return 1;
}
