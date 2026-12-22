/* RAC5 role
 * Symbol: func_15F298
 * Name: FindNearestTargetInView
 * Kind: descriptive
 * Subsystem: Weapons / Target selection
 * Confidence: medium
 * Behavior: Walks the record range from D_0021C450 to D_0021C454 and keeps
 *   the nearest record that is active, not of an excluded kind, within the
 *   given radius and inside a narrow cone in front of the object. For the
 *   record found it writes the unit direction from the given point to the
 *   record, raised by a height from its template, and returns the record.
 *   Returns null when nothing qualifies.
 * Evidence: The loop compares squared distance with the squared radius and
 *   the normalized planar dot product with 0.92718, then normalizes the final
 *   direction with sqrtf. The record kinds 15 to 19 that are skipped are not
 *   identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x15F298; one complete USA placement
 */

/* LEVEL_02.REL:0x15F298 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x28];
    float h_28;
    char pad_2C[8];
} Sub;

typedef struct {
    char pad_00[4];
    Sub *recs_04;
} Tmpl;

typedef struct Rec {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[4];
    Tmpl *tmpl_40;
    unsigned char idx_44;
    unsigned char kind_45;
    char pad_46[0x3A];
} Rec;

typedef struct {
    char pad_00[0x20];
    float dx_20;
    char pad_24[4];
    float dz_28;
    char pad_2C[4];
    Vec3 pos_30;
} Obj;

extern Rec *D_0021C450;
extern Rec *D_0021C454;

extern float sqrtf(float x);

static __inline__ void Sub3(float *out, Vec3 *a, Vec3 *b)
{
    out[0] = a->x - b->x;
    out[1] = a->y - b->y;
    out[2] = a->z - b->z;
}

static __inline__ float Dot2(float *dir, float *v)
{
    return dir[0] * v[0] + dir[2] * v[2];
}

Rec *func_15F298(float radius, Obj *o, float *p3, float *p4)
{
    Rec *rec;
    Rec *best;
    float bestd;
    float r2;
    float dot;
    float d2;
    float inv;
    float v[3];

    best = 0;
    r2 = radius * radius;
    bestd = 10000.0f;
    for (rec = D_0021C450; rec != D_0021C454; rec++) {
        if (rec->kind_45 != 0 && (unsigned int)(rec->kind_45 - 0xF) >= 5) {
            Sub3(v, &rec->pos_30, &o->pos_30);
            dot = Dot2(&o->dx_20, v);
            if (!(dot < 0.0f)) {
                d2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
                if (!(r2 < d2) && !(d2 < 0.01f)) {
                    if (best == 0 || !(bestd < d2)) {
                        if (!(dot / sqrtf(d2) < 0.92718f)) {
                            if (best == 0 || d2 < bestd) {
                                bestd = d2;
                                best = rec;
                            }
                        }
                    }
                }
            }
        }
    }
    if (best != 0) {
        Sub3(v, &best->pos_30, (Vec3 *)p3);
        v[1] = v[1] + best->tmpl_40->recs_04[best->idx_44].h_28;
        inv = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        p4[0] = inv * v[0];
        p4[1] = inv * v[1];
        p4[2] = inv * v[2];
        return best;
    }
    return 0;
}
