/* RAC5 role
 * Symbol: func_1BA4B8
 * Name: SweepAndMoveBySurfaceState
 * Kind: descriptive
 * Subsystem: Surface movement
 * Confidence: medium
 * Behavior: Sweeps the collision sphere of the object along the given
 *   displacement with func_1BA860, which corrects the displacement on contact,
 *   then applies it with func_1BBB28 and returns its result. The contact
 *   outputs of the sweep are not used.
 * Evidence: func_1BBB28 selects the movement routine from the state word at
 *   +0x40 of the first argument. Both calls receive the same object and
 *   configuration. The class of the objects is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1BA4B8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06:0x1BA4B8 -- placement copy of LEVEL_01_1CDFE0.c: builds two work vectors with the first helper and returns the second helper's result. */
typedef struct Obj Obj;
typedef struct Cfg Cfg;

extern int func_1BA860(Obj *, float *, float *, float *, int, Cfg *, int);
extern int func_1BBB28(Obj *, int, float *, Cfg *, int);

int func_1BA4B8(Obj *o, int p1, float *dir, Cfg *cfg, int p4, int p5)
{
    float v[2][4];

    func_1BA860(o, dir, v[0], v[1], p1, cfg, p5);
    return func_1BBB28(o, p1, dir, cfg, p4);
}
