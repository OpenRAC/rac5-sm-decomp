/* RAC5 role
 * Symbol: func_19E9D8
 * Name: SweepAndMoveBySurfaceState
 * Kind: descriptive
 * Subsystem: Surface movement
 * Confidence: medium
 * Behavior: Sweeps the collision sphere of the object along the given
 *   displacement with func_19ED80, which corrects the displacement on contact,
 *   then applies it with func_1A0048 and returns its result. The contact
 *   outputs of the sweep are not used.
 * Evidence: func_1A0048 selects the movement routine from the state word at
 *   +0x40 of the first argument. Both calls receive the same object and
 *   configuration. The class of the objects is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x19E9D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24:0x19E9D8 -- placement copy of LEVEL_01_1CDFE0.c: builds two work vectors with the first helper and returns the second helper's result. */
typedef struct Obj Obj;
typedef struct Cfg Cfg;

extern int func_19ED80(Obj *, float *, float *, float *, int, Cfg *, int);
extern int func_1A0048(Obj *, int, float *, Cfg *, int);

int func_19E9D8(Obj *o, int p1, float *dir, Cfg *cfg, int p4, int p5)
{
    float v[2][4];

    func_19ED80(o, dir, v[0], v[1], p1, cfg, p5);
    return func_1A0048(o, p1, dir, cfg, p4);
}
