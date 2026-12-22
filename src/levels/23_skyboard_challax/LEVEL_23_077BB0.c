/* RAC5 role
 * Symbol: func_077BB0
 * Name: AccumulateHomingStep
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: medium
 * Behavior: Lets func_077B50 add to the output vector first and stops when
 *   the record group of the object is empty. It then adds a vertical step from
 *   the current record, or half of the object rate when the record has none
 *   and drift is requested. When following is requested it adds the unit
 *   direction from the object to the target position, scaled by the step
 *   length of the record or by 1.
 * Evidence: The current record is read from the group by the index byte with
 *   a stride of 0x34. The target is the object returned by func_0011D8 or the
 *   default D_001EAF40, and both keep a position at offset 0x30. What the
 *   record table represents is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x077BB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x077BB0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x28];
    float lift;
    float step;
    char pad_30[4];
} Entry;

typedef struct {
    char pad_00[4];
    Entry *entries;
    char pad_08[0x34];
    unsigned char count;
} Group;

typedef struct {
    char pad_00[0x14];
    float rate;
    char pad_18[0x18];
    Vec3 pos;
    char pad_3C[4];
    Group *group;
    unsigned char index;
} Obj;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
} Target;

extern Target D_001EAF40;
extern float sqrtf(float x);
extern void func_077B50(Obj *o, Vec3 *out);
extern char *func_0011D8(void);

static __inline__ Entry *CurrentEntry(Obj *o)
{
    return (Entry *)(o->index * 0x34 + (int)o->group->entries);
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, float k)
{
    d->x += a->x * k;
    d->y += a->y * k;
    d->z += a->z * k;
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Normalize3(Vec3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.384185791015625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

void func_077BB0(Obj *o, Vec3 *out, int follow, int drift)
{
    Vec3 to;
    Vec3 dir;
    Target *target;
    float lift;
    float rate;
    float scale;

    func_077B50(o, out);
    if (o->group->count == 0) {
        return;
    }
    lift = CurrentEntry(o)->lift;
    rate = o->rate;
    if (lift != 0.0f) {
        out->y += lift * rate;
    } else if (drift != 0) {
        out->y += rate * 0.5f;
    }
    if (follow == 0) {
        return;
    }
    target = func_0011D8() != 0 ? (Target *)func_0011D8() : &D_001EAF40;
    Copy3(&to, &target->pos);
    Sub3(&dir, &to, &o->pos);
    Normalize3(&dir);
    scale = CurrentEntry(o)->step != 0.0f ? CurrentEntry(o)->step : 1.0f;
    AddScaled(out, &dir, scale);
}
