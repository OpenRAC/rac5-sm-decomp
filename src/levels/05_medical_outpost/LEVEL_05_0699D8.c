/* RAC5 role
 * Symbol: func_0699D8
 * Name: UpdateRibbonTrail
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: high
 * Behavior: Runs one step of a ribbon effect. func_069DC8 advances the
 *   ribbon from the source point toward the goal, or ends it when the last
 *   argument is zero. While the ribbon has recorded points, func_06AB50 moves
 *   its nodes and func_06A1B0 receives the ribbon and the source; an inactive
 *   ribbon with one remaining point is reset with func_069A50.
 * Evidence: The count of recorded points is the byte at 0x206 and the active
 *   flag the byte at 0x200. func_06AB50 is described as the trail update of a
 *   twelve-node ring. func_06A1B0 has not been read in detail; it is taken to
 *   be the drawing step.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0699D8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0699D8 */
struct Obj {
    unsigned char pad0[0x200];
    unsigned char b200;
    unsigned char pad1[0x206 - 0x201];
    unsigned char b206;
};

void func_069DC8(struct Obj *o, void *source, void *goal, int enabled);
void func_06AB50(struct Obj *o);
void func_06A1B0(struct Obj *o, void *source);
void func_069A50(struct Obj *o);

void func_0699D8(struct Obj *o, void *source, void *goal, int enabled)
{
    func_069DC8(o, source, goal, enabled);
    if (o->b206 != 0) {
        func_06AB50(o);
        func_06A1B0(o, source);
        if (o->b200 == 0) {
            if (o->b206 == 1) {
                func_069A50(o);
            }
        }
    }
}
