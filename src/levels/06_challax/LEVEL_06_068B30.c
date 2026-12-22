/* RAC5 role
 * Symbol: func_068B30
 * Name: UpdateRibbonTrail
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: high
 * Behavior: Runs one step of a ribbon effect. func_068F20 advances the
 *   ribbon from the source point toward the goal, or ends it when the last
 *   argument is zero. While the ribbon has recorded points, func_069CA8 moves
 *   its nodes and func_069308 receives the ribbon and the source; an inactive
 *   ribbon with one remaining point is reset with func_068BA8.
 * Evidence: The count of recorded points is the byte at 0x206 and the active
 *   flag the byte at 0x200. func_069CA8 is described as the trail update of a
 *   twelve-node ring. func_069308 has not been read in detail; it is taken to
 *   be the drawing step.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x068B30; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x068B30 */
struct Obj {
    unsigned char pad0[0x200];
    unsigned char b200;
    unsigned char pad1[0x206 - 0x201];
    unsigned char b206;
};

void func_068F20(struct Obj *o, void *source, void *goal, int enabled);
void func_069CA8(struct Obj *o);
void func_069308(struct Obj *o, void *source);
void func_068BA8(struct Obj *o);

void func_068B30(struct Obj *o, void *source, void *goal, int enabled)
{
    func_068F20(o, source, goal, enabled);
    if (o->b206 != 0) {
        func_069CA8(o);
        func_069308(o, source);
        if (o->b200 == 0) {
            if (o->b206 == 1) {
                func_068BA8(o);
            }
        }
    }
}
