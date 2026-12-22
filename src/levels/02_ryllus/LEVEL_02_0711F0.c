/* RAC5 role
 * Symbol: func_0711F0
 * Name: UpdateRibbonTrail
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: high
 * Behavior: Runs one step of a ribbon effect. func_0715E0 advances the
 *   ribbon from the source point toward the goal, or ends it when the last
 *   argument is zero. While the ribbon has recorded points, func_072368 moves
 *   its nodes and func_0719C8 receives the ribbon and the source; an inactive
 *   ribbon with one remaining point is reset with func_071268.
 * Evidence: The count of recorded points is the byte at 0x206 and the active
 *   flag the byte at 0x200. func_072368 is described as the trail update of a
 *   twelve-node ring. func_0719C8 has not been read in detail; it is taken to
 *   be the drawing step.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0711F0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0711F0 */
struct Obj {
    unsigned char pad0[0x200];
    unsigned char b200;
    unsigned char pad1[0x206 - 0x201];
    unsigned char b206;
};

void func_0715E0(struct Obj *o, void *source, void *goal, int enabled);
void func_072368(struct Obj *o);
void func_0719C8(struct Obj *o, void *source);
void func_071268(struct Obj *o);

void func_0711F0(struct Obj *o, void *source, void *goal, int enabled)
{
    func_0715E0(o, source, goal, enabled);
    if (o->b206 != 0) {
        func_072368(o);
        func_0719C8(o, source);
        if (o->b200 == 0) {
            if (o->b206 == 1) {
                func_071268(o);
            }
        }
    }
}
