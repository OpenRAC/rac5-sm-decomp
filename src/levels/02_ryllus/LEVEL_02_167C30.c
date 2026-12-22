/* RAC5 role
 * Symbol: func_167C30
 * Name: PlaceSquadOnRings
 * Kind: descriptive
 * Subsystem: Artificial intelligence / Squad placement
 * Confidence: high
 * Behavior: Places the members of one squad around a centre. Members with
 *   flag 4 go to the inner ring and members with flag 2 to the outer ring;
 *   both lists start from the bearing of each member. The angles of the inner
 *   ring are spaced and turned into spots. A member whose inner spot is not
 *   free and who finds no other one loses flag 4 and moves to the outer ring.
 *   The outer ring is then spaced and placed in the same way, and each outer
 *   spot is adjusted to valid ground.
 * Evidence: atan2f gives the bearings, func_168278 spaces the angles,
 *   func_168A50 writes the spots from radius and angle, func_031128 tests a
 *   spot, func_167F58 looks for another angle and func_031200 adjusts the
 *   outer spots. The two radii and the preferred members are fields of the
 *   group; the class name is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x167C30; one complete USA placement
 */

/* LEVEL_02.REL:0x167C30 */
typedef struct {
    float x;
    float z;
} Spot;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad0[0x30];
    Vec4 pos;
} Actor;

typedef struct {
    Actor *actor;
    Spot *spot;
    char pad8[0xC];
    unsigned char flags;
    char pad15;
    unsigned char squad;
    char pad17;
} Member;

typedef struct {
    Member members[8];
    char padC0[4];
    int inner;
    int outer;
    char padCC[8];
    float innerRadius;
    float outerRadius;
} Group;

extern float atan2f(float y, float x);
extern void func_168278(float *angles, Member **ids, unsigned int count, int *preferred, float gap);
extern void func_168A50(float radius, Member **list, float *angles, unsigned int count, Vec4 *center);
extern int func_031128(Spot *spot, Vec4 *pos, int check, float radius);
extern int func_167F58(Member *m, float *angles, unsigned int count, unsigned int self, Vec4 *center, float radius);
extern int func_031200(Spot *spot, Vec4 *pos, int flag);

void func_167C30(Group *g, unsigned char squad, Vec4 *center)
{
    float innerAngles[8];
    float wanted[8];
    Member *inner[8];
    float outerAngles[8];
    Member *outer[8];
    Vec4 v;
    unsigned int innerCount = 0;
    unsigned int outerCount = 0;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        Member *m = &g->members[i];
        if (m->actor != 0 && m->squad == squad) {
            float dx = m->actor->pos.x - center->x;
            float dz = m->actor->pos.z - center->z;
            if (m->flags & 4) {
                inner[innerCount] = m;
                wanted[innerCount] = innerAngles[innerCount] = atan2f(dz, dx);
                innerCount++;
            } else if (m->flags & 2) {
                outer[outerCount] = m;
                outerAngles[outerCount] = atan2f(dz, dx);
                outerCount++;
            }
        }
    }
    func_168278(innerAngles, inner, innerCount, &g->inner, 0.7853982f);
    func_168A50(g->innerRadius, inner, innerAngles, innerCount, center);
    for (i = 0; i < innerCount; i++) {
        Member *m = inner[i];
        v.x = m->spot->x;
        v.y = center->y;
        v.z = m->spot->z;
        v.w = 0.0f;
        if (func_031128(m->spot, &v, 1, 0.75f) == 0 && func_167F58(m, innerAngles, innerCount, i, center, g->innerRadius) == 0) {
            innerCount--;
            m->flags &= ~4;
            outer[outerCount] = m;
            outerAngles[outerCount] = wanted[i];
            outerCount++;
            inner[i] = inner[innerCount];
            innerAngles[i] = innerAngles[innerCount];
            wanted[i] = wanted[innerCount];
            i--;
        }
    }
    if (outerCount != 0) {
        func_168278(outerAngles, outer, outerCount, &g->outer, 0.3926991f);
        func_168A50(g->outerRadius, outer, outerAngles, outerCount, center);
        for (i = 0; i < outerCount; i++) {
            Member *m = outer[i];
            Spot *spot = m->spot;
            v.x = spot->x;
            v.z = spot->z;
            v.y = m->actor->pos.y;
            func_031200(m->spot, &v, 1);
            spot->x = v.x;
            spot->z = v.z;
        }
    }
}
