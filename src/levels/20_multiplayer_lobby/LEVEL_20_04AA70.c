/* RAC5 role
 * Symbol: func_04AA70
 * Name: SweepMovementAgainstWorld
 * Kind: descriptive
 * Subsystem: Player / Collision
 * Confidence: high
 * Behavior: Checks the last movement of an object for contacts. It splits
 *   the movement into steps of at most 0.4 units, looks for a contact of a 0.4
 *   unit sphere at every step and confirms it with a ray test along the
 *   movement. On the first confirmed contact the hit is applied, the object is
 *   moved back to the contact point and its motion fields are reset.
 * Evidence: func_01B318 returns the distance of a sphere to the world and
 *   fills a hit record, func_0D3D38 is the ray against sphere test,
 *   func_04A5F0 runs the callbacks of nearby objects, and func_04A890 resets
 *   the motion fields. Contacts of kind 1 with flag 0x100 are skipped; the
 *   meaning of that flag is unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x04AA70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x04AA70 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[12];
    Vec3 pos;
    char pad_3C[0x560];
    int owner_59C;
} Object;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    char pad_0E[6];
    int kind;
    char pad_18[8];
} Hit;

extern Vec3 D_00124858;

extern float sqrtf(float x);
extern float ceilf(float x);
extern void func_0DC890(Vec3 *out, Object *m, Vec3 *v);
extern float func_01B318(Vec3 *position, Hit *hit, Vec3 *center, float radius, int mask, int value, unsigned int excluded);
extern int func_0D3D38(float *out, Vec3 *start, Vec3 *direction, float length, float square, Vec3 *center);
extern void func_04A5F0(Vec3 *position, float radius, float force, int type, int amount, Vec3 *direction, int owner, int flag);
extern void func_04A890(Object *o, void *track, float length);
extern void func_04A720(Object *o, float decrement);

static __inline__ void Add(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *o, float k, Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void AddScaled(Vec3 *o, Vec3 *a, Vec3 *d, float k)
{
    o->x = a->x + d->x * k;
    o->y = a->y + d->y * k;
    o->z = a->z + d->z * k;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

void func_04AA70(Object *object, Vec3 *movement, void *track)
{
    Vec3 offset;
    Vec3 end;
    Vec3 start;
    Vec3 direction;
    Vec3 step;
    Vec3 point;
    Vec3 contact;
    Hit hit;
    float distance;
    float length;
    float steps;
    float inverse;
    float fraction;
    float radius;
    int count;
    int found;
    int i;

    func_0DC890(&offset, object, &D_00124858);
    Add(&end, &object->pos, &offset);
    Sub(&start, &end, movement);
    length = Sqrt(Dot(movement, movement));
    if (length < 0.00048828125f) {
        return;
    }
    inverse = 1.0f / length;
    Scale(&direction, inverse, movement);
    steps = ceilf(length * 2.5f);
    count = (int)steps;
    fraction = 1.0f / steps;
    Scale(&step, fraction, movement);
    point = start;
    found = 0;
    for (i = 0; i < count; i++) {
        Add(&point, &point, &step);
        radius = func_01B318(&contact, &hit, &point, 0.4f, 0x68, 0, 0);
        if (hit.kind == 1 && (hit.flags & 0x100) != 0) {
            continue;
        }
        if (0.4f - radius >= 0.1f) {
            if (func_0D3D38(&distance, &start, &direction, length, 0.16000001f, &contact)) {
                found = 1;
                AddScaled(&point, &start, &direction, distance);
                break;
            }
        }
    }
    if (found) {
        func_04A5F0(&contact, 0.4f, 1.0f, 2, 1, &direction, object->owner_59C, 0);
        Sub(&object->pos, &point, &offset);
        func_04A890(object, track, length);
        func_04A720(object, 1.0f);
    }
}
