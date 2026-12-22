/* RAC5 role
 * Symbol: func_068970
 * Name: UpdateRibbonTrail
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: high
 * Behavior: Runs one step of a ribbon effect. func_068D60 advances the
 *   ribbon from the source point toward the goal, or ends it when the last
 *   argument is zero. While the ribbon has recorded points, func_069AE8 moves
 *   its nodes and func_069148 receives the ribbon and the source; an inactive
 *   ribbon with one remaining point is reset with func_0689E8.
 * Evidence: The count of recorded points is the byte at 0x206 and the active
 *   flag the byte at 0x200. func_069AE8 is described as the trail update of a
 *   twelve-node ring. func_069148 has not been read in detail; it is taken to
 *   be the drawing step.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x068970; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x068970 */
struct Obj {
    unsigned char pad0[0x200];
    unsigned char b200;
    unsigned char pad1[0x206 - 0x201];
    unsigned char b206;
};

void func_068D60(struct Obj *o, void *source, void *goal, int enabled);
void func_069AE8(struct Obj *o);
void func_069148(struct Obj *o, void *source);
void func_0689E8(struct Obj *o);

void func_068970(struct Obj *o, void *source, void *goal, int enabled)
{
    func_068D60(o, source, goal, enabled);
    if (o->b206 != 0) {
        func_069AE8(o);
        func_069148(o, source);
        if (o->b200 == 0) {
            if (o->b206 == 1) {
                func_0689E8(o);
            }
        }
    }
}
