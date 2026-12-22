/* RAC5 role
 * Symbol: func_06BD70
 * Name: UpdateRibbonTrail
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: high
 * Behavior: Runs one step of a ribbon effect. func_06C160 advances the
 *   ribbon from the source point toward the goal, or ends it when the last
 *   argument is zero. While the ribbon has recorded points, func_06CEE8 moves
 *   its nodes and func_06C548 receives the ribbon and the source; an inactive
 *   ribbon with one remaining point is reset with func_06BDE8.
 * Evidence: The count of recorded points is the byte at 0x206 and the active
 *   flag the byte at 0x200. func_06CEE8 is described as the trail update of a
 *   twelve-node ring. func_06C548 has not been read in detail; it is taken to
 *   be the drawing step.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x06BD70; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x06BD70 */
struct Obj {
    unsigned char pad0[0x200];
    unsigned char b200;
    unsigned char pad1[0x206 - 0x201];
    unsigned char b206;
};

void func_06C160(struct Obj *o, void *source, void *goal, int enabled);
void func_06CEE8(struct Obj *o);
void func_06C548(struct Obj *o, void *source);
void func_06BDE8(struct Obj *o);

void func_06BD70(struct Obj *o, void *source, void *goal, int enabled)
{
    func_06C160(o, source, goal, enabled);
    if (o->b206 != 0) {
        func_06CEE8(o);
        func_06C548(o, source);
        if (o->b200 == 0) {
            if (o->b206 == 1) {
                func_06BDE8(o);
            }
        }
    }
}
