/* RAC5 role
 * Symbol: func_06AF88
 * Name: UpdateRibbonTrail
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: high
 * Behavior: Runs one step of a ribbon effect. func_06B378 advances the
 *   ribbon from the source point toward the goal, or ends it when the last
 *   argument is zero. While the ribbon has recorded points, func_06C100 moves
 *   its nodes and func_06B760 receives the ribbon and the source; an inactive
 *   ribbon with one remaining point is reset with func_06B000.
 * Evidence: The count of recorded points is the byte at 0x206 and the active
 *   flag the byte at 0x200. func_06C100 is described as the trail update of a
 *   twelve-node ring. func_06B760 has not been read in detail; it is taken to
 *   be the drawing step.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x06AF88; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x06AF88 */
struct Obj {
    unsigned char pad0[0x200];
    unsigned char b200;
    unsigned char pad1[0x206 - 0x201];
    unsigned char b206;
};

void func_06B378(struct Obj *o, void *source, void *goal, int enabled);
void func_06C100(struct Obj *o);
void func_06B760(struct Obj *o, void *source);
void func_06B000(struct Obj *o);

void func_06AF88(struct Obj *o, void *source, void *goal, int enabled)
{
    func_06B378(o, source, goal, enabled);
    if (o->b206 != 0) {
        func_06C100(o);
        func_06B760(o, source);
        if (o->b200 == 0) {
            if (o->b206 == 1) {
                func_06B000(o);
            }
        }
    }
}
