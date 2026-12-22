/* RAC5 role
 * Symbol: func_1177A0
 * Name: AirRaceSpeedSurface::update
 * Kind: recovered
 * Subsystem: Air race / Speed surface
 * Confidence: high
 * Behavior: Per-frame update of a speed surface of the air race. It advances
 *   the phases of the surface; in state 1 it also tests the player against the
 *   surface, draws it when the draw flag is set, clears that flag and adds the
 *   surface to the list of near objects.
 * Evidence: The class table of the module names this function as the update
 *   callback of AirRaceSpeedSurface. func_117970 advances the four phase
 *   counters, func_117810 tests a point against the box of the surface,
 *   func_117F90 draws the surface and func_117D58 fills the list.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x1177A0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x1177A0 */
typedef struct { char pad_00[0x10D]; unsigned char pending; } State;
typedef struct { char pad_00[0x45]; unsigned char state; char pad_46[0x58 - 0x46]; State *st; } Obj;

extern void func_117970(Obj *o);
extern void func_117810(Obj *o);
extern void func_117F90(Obj *o);
extern void func_117D58(Obj *o);

void func_1177A0(Obj *o)
{
    State *st = o->st;

    if (o != 0) {
        func_117970(o);
        if (o->state == 1) {
            func_117810(o);
            if (st->pending != 0) {
                func_117F90(o);
                st->pending = 0;
            }
            func_117D58(o);
        }
    }
}
