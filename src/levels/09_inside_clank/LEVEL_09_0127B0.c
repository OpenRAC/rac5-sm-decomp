/* RAC5 role
 * Symbol: func_0127B0
 * Name: AddExplosionShake
 * Kind: descriptive
 * Subsystem: Hero / Explosion effects
 * Confidence: medium
 * Behavior: Does nothing when there is no active hero. Compares the squared
 *   distance from the point to the hero with the outer radius value; inside
 *   it, reduces the strength linearly between the two radii and adds a push of
 *   that strength away from the point to the hero entry of a push table,
 *   straight up when the points coincide. It then takes a slot in an
 *   eight-entry ring, replacing the entry with the smallest remaining value
 *   when the ring is full, and starts an effect record there.
 * Evidence: func_0011D8 returns the hero record or 0, func_001020 the hero
 *   index, and func_011E10 fills the effect record from the point and the
 *   float arguments. D_00216D08 is the push table and D_00216CF0 the ring;
 *   what the effect is used for is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0127B0; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0127B0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Actor;

typedef struct {
    char pad00[0x1C];
    float f1C;
    char pad20[4];
} Slot;

typedef struct {
    char pad00[0x40];
    Slot e[8];
    char pad160[0x160 - 0x40 - 8 * 0x24];
    int count;
} Ring;

extern Vec3 D_00216D08[];
extern Ring D_00216CF0;
extern float sqrtf(float x);

extern char *func_0011D8(void);
extern int func_001020(void);
extern void func_011E10(float *a0, float *a1, float f12, float f13, float f14, float f15, float f16);

static __inline__ void ScaleVec(Vec3 *dst, Vec3 *a, float k)
{
    dst->x = k * a->x;
    dst->y = k * a->y;
    dst->z = k * a->z;
}

static __inline__ void AddVec(Vec3 *dst, Vec3 *a)
{
    dst->x += a->x;
    dst->y += a->y;
    dst->z += a->z;
}

void func_0127B0(Vec3 *p, float a, float b, float c, float d, float e, float g)
{
    Actor *act;
    Vec3 *ap;
    int idx;
    Slot *best;
    Slot *s;
    int i;
    Vec3 dv;
    Vec3 out;
    float len;
    float k;

    act = (Actor *)func_0011D8();
    idx = func_001020();
    if (act == 0) {
        return;
    }
    ap = &act->pos;
    dv.x = ap->x - p->x;
    dv.y = ap->y - p->y;
    dv.z = ap->z - p->z;
    len = dv.x * dv.x + dv.y * dv.y + dv.z * dv.z;
    if (len < b) {
        if (a < len) {
            c = c * (1.0f - (len - a) / (b - a));
        }
        if (len < 1.0000001111620804e-06f) {
            out.x = 0.0f;
            out.y = c;
            out.z = 0.0f;
        } else {
            k = c * (1.0f / sqrtf(len));
            ScaleVec(&out, &dv, k);
        }
        AddVec(D_00216D08 + idx, &out);
    }
    if (D_00216CF0.count == 8) {
        best = &D_00216CF0.e[0];
        for (i = 1; i != 8; i++) {
            if (best->f1C > D_00216CF0.e[i].f1C) {
                best = &D_00216CF0.e[i];
            }
        }
        s = best;
    } else {
        s = &D_00216CF0.e[D_00216CF0.count];
        D_00216CF0.count = D_00216CF0.count + 1;
    }
    func_011E10((float *)s, &p->x, a, b, d, e, g);
}
