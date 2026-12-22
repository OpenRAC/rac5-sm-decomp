/* RAC5 role
 * Symbol: func_1EEA08
 * Name: ProbeAheadForSameKindObstacle
 * Kind: descriptive
 * Subsystem: Moby / Forward probe
 * Confidence: high
 * Behavior: Casts a short ray along the forward axis of the object, starting
 *   slightly behind and 0.2 above its position, while a bit in its record
 *   excludes the object itself. It returns the distance to the hit, or zero
 *   when nothing was hit. When the hit object has the same table key but a
 *   different forward axis, it stores that object in the record and also
 *   returns zero.
 * Evidence: func_021658 is the accepted mesh contact query with a distance
 *   limit, a contact record and a direction; hit kind 2 means that the contact
 *   holds an object. The bit 8 in the record flags is set only around the
 *   query. The purpose of the stored object is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1EEA08; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1EEA08 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Entry {
    char pad_00[0x20];
    int key;
    char pad_24[0x10];
} Entry;

typedef struct Tab {
    char pad_00[4];
    Entry *entries;
} Tab;

struct Obj;

typedef struct Rec {
    char pad_00[0xC];
    unsigned short flags;
    char pad_0E[0xA];
    struct Obj *hit;
} Rec;

typedef struct Obj {
    char pad_00[0x20];
    Vec3 a;
    char pad_2C[4];
    Vec3 b;
    char pad_3C[4];
    Tab *tab;
    unsigned char idx;
    char pad_45[0x13];
    Rec *rec;
} Obj;

typedef struct Hit {
    float normal[3];
    unsigned int surface;
    Obj *obj;
    int kind;
} Hit;

typedef struct Range {
    float distance;
    int pad_04;
} Range;

typedef struct Flag {
    unsigned char v;
} Flag;

extern float fabsf(float x);
extern int func_021658(float dist, float *out, Hit *h, Vec3 *p, Vec3 *dir, int n, int z0, int z1);

static __inline__ int Near(float a, float b)
{
    return fabsf(a - b) <= 1.0e-5f;
}

static __inline__ Flag Same(Vec3 *a, Vec3 *b)
{
    Flag same;

    same.v = 0;
    if ((unsigned char)Near(a->x, b->x) && (unsigned char)Near(a->y, b->y) &&
        (unsigned char)Near(a->z, b->z))
        same.v = 1;
    return same;
}

static __inline__ void Scale(Vec3 *o, Vec3 *a, float s)
{
    o->x = a->x * s;
    o->y = a->y * s;
    o->z = a->z * s;
}

static __inline__ void Add(Vec3 *o, Vec3 *a)
{
    o->x = o->x + a->x;
    o->y = o->y + a->y;
    o->z = o->z + a->z;
}

float func_1EEA08(float reach, Obj *self)
{
    Hit h;
    Vec3 v;
    Range out;
    Rec *rec = self->rec;

    h.kind = 0;
    h.obj = 0;
    out.distance = 0.0f;
    Scale(&v, &self->a, -0.125f);
    v.y += 0.2f;
    Add(&v, &self->b);
    rec->flags |= 8;
    func_021658(reach, &out.distance, &h, &v, &self->a, 8, 0, 0);
    rec->flags &= ~8;
    if (h.kind == 2 && h.obj->tab->entries[h.obj->idx].key == self->tab->entries[self->idx].key) {
        if (!Same(&h.obj->a, &self->a).v) {
            rec->hit = h.obj;
            return 0.0f;
        }
    }
    if (h.kind != 0)
        return out.distance;
    return 0.0f;
}
