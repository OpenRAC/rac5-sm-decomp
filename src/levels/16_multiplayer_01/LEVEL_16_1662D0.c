/* RAC5 role
 * Symbol: func_1662D0
 * Name: PowerCell_Update
 * Kind: descriptive
 * Subsystem: Multiplayer / Power cell
 * Confidence: high
 * Behavior: Per-frame update of a power cell. State 1 tumbles the cell and
 *   draws its markers, state 2 only checks the players and draws, state 3
 *   looks for a carrier, state 4 shuts the cell down, state 5 lets it fall
 *   until it lands and then enters state 6, and state 6 runs its own step,
 *   tumbles and draws.
 * Evidence: The class table names this callback PowerCell::update.
 *   func_167280 moves the falling cell and returns 1 on the ground,
 *   func_1668E8 tests the players near the cell and func_167BF0 draws the
 *   markers.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1662D0; one complete USA placement
 */

/* LEVEL_16.REL:0x1662D0 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} Obj;

extern void func_167430(Obj *o, float dt);
extern int func_1668E8(Obj *o);
extern void func_167BF0(Obj *o);
extern void func_06F940(Obj *o, int a);
extern int func_166AC0(Obj *o);
extern void func_1673D0(Obj *o);
extern int func_167280(Obj *o, float dt);
extern void func_1679A8(Obj *o);
extern void func_167DB0(Obj *o, float dt);

void func_1662D0(Obj *o, float dt)
{
    unsigned char st;

    st = o->state;
    if (st == 1) {
        func_167430(o, dt);
        func_1668E8(o);
        func_167BF0(o);
    } else if (st == 2) {
        func_1668E8(o);
        func_167BF0(o);
    } else if (st == 4) {
        func_06F940(o, 1);
    } else if (st == 3) {
        if (func_166AC0(o) == 0) {
            func_1673D0(o);
        }
    } else if (st == 5) {
        if (func_1668E8(o) == 0) {
            if (func_167280(o, dt) != 0) {
                func_1679A8(o);
                o->state = 6;
            }
        }
        func_167BF0(o);
    } else if (st == 6) {
        func_167DB0(o, dt);
        func_167430(o, dt);
        func_167BF0(o);
        func_1668E8(o);
    }
}
