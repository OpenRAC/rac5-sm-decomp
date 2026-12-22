/* RAC5 role
 * Symbol: func_143680
 * Name: PlacePointFromBasis
 * Kind: descriptive
 * Subsystem: Weapons / Muzzle point
 * Confidence: medium
 * Behavior: Transforms the offset selected by the record's type byte with
 *   the shared matrix D_0024C650, adds the record's own X and Z offsets, and
 *   stores the point and its distance to the object. It then casts a ray of
 *   that length from the point along the matrix's third axis, with the
 *   record's bit 8 set during the query. When something is hit closer than
 *   that distance, the point is recomputed from the default offset D_00230608
 *   and the distance is measured again.
 * Evidence: func_021640 is the accepted mesh contact query with distance,
 *   origin, direction and filter arguments. The offset table D_002305D8 holds
 *   one vector per type. That the point is a muzzle or a similar attachment is
 *   an inference.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x143680; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x143680 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Mat4 {
    float m[16];
} Mat4;

typedef struct Info {
    char pad_00[0xC];
    unsigned short flags;
    char pad_0E[0x52];
    Vec3 ofs;
    char pad_6C[0x82];
    unsigned char type;
} Info;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos;
} Obj;

typedef struct Hit {
    short w0[6];
    unsigned short flags;
    short w1[5];
} Hit;

extern float sqrtf(float x);
extern Mat4 D_0024C650;
extern Vec3 D_002305D8[];
extern Vec3 D_00230608;
extern int func_021640(float distance, float *output, Hit *contact, const float *origin, const float *direction,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void MulAdd(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Transform(Vec3 *out, Mat4 *m, Vec3 *v)
{
    MulAdd(out, (Vec3 *)&m->m[12], (Vec3 *)&m->m[0], v->x);
    MulAdd(out, out, (Vec3 *)&m->m[4], v->y);
    MulAdd(out, out, (Vec3 *)&m->m[8], v->z);
}

static __inline__ float Dist(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

void func_143680(Obj *ob, Info *info, Vec3 *out, float *len)
{
    Vec3 d;
    Hit hit;
    float t;

    Copy3(&d, &D_002305D8[info->type]);
    Transform(out, &D_0024C650, &d);
    out->x += info->ofs.x;
    out->z += info->ofs.z;
    *len = Dist(out, &ob->pos);
    t = 100.0f;
    info->flags |= 8;
    func_021640(*len, &t, &hit, &out->x, &D_0024C650.m[8], 0x68, 0, 0);
    info->flags &= ~8;
    if (t < *len) {
        Copy3(&d, &D_00230608);
        MulAdd(out, (Vec3 *)&D_0024C650.m[12], (Vec3 *)&D_0024C650.m[4], d.y);
        MulAdd(out, out, (Vec3 *)&D_0024C650.m[8], d.z);
        *len = Dist(out, &ob->pos);
    }
}
