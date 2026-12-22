/* RAC5 role
 * Symbol: func_1D5200
 * Name: PushGroupMembersInRadius
 * Kind: descriptive
 * Subsystem: Actors / Area damage
 * Confidence: high
 * Behavior: Goes through the members of a group and, for every one except a
 *   given object whose circle overlaps a radius around a point in the XZ
 *   plane, calls its hit callback with the damage. When the force is not close
 *   to 0, it also calls the push callback of the member body with a point on
 *   the rim of the member and a velocity of force divided by mass, along a
 *   given direction or away from the center. Returns 1 when at least one
 *   member was hit.
 * Evidence: func_1D7428 gives the radius of a member. The caller
 *   LEVEL_04:0x1D8388 uses it when a proximity charge goes off, with radius
 *   1.5, damage 2.0 and no direction. The names of the callbacks are taken
 *   from their arguments; the constant arguments 2 and 1 of the hit callback
 *   are not explained.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D5200; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1D5200 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Obj Obj;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Obj *o, float damage, int a, int b, const Vec3 *center, int c, void *source);
} Class;

struct Obj {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Class *class_40;
};

typedef struct {
    int unknown_00;
    void (*push)(Obj *o, void *source, const Vec2 *velocity, const Vec2 *point, int a);
    char pad_08[8];
    float mass;
} Body;

typedef struct {
    Obj *o;
    Body *body;
} Member;

typedef struct {
    Member members[8];
    char pad_40[4];
    unsigned char count;
} Group;

typedef struct {
    char pad_00[0x58];
    Group *group;
} Host;

extern float func_1D7428(Obj *o);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SubtractXZ(Vec2 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float Dot(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static __inline__ void Scale(Vec2 *out, const Vec2 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
}

static __inline__ void Multiply(Vec2 *out, float k, const Vec2 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
}

static __inline__ void MultiplyXZ(Vec2 *out, float k, const Vec3 *in)
{
    out->x = k * in->x;
    out->y = k * in->z;
}

static __inline__ void AddScaledXZ(Vec2 *out, const Vec3 *a, const Vec2 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->z + b->y * k;
}

static __inline__ int IsWithin(float x, float limit)
{
    return fabsf(x) <= limit;
}

int func_1D5200(Host *host, Obj *skip, const Vec3 *center, void *source, float radius, float damage, float force, const Vec3 *direction)
{
    Group *group = host->group;
    int hit = 0;
    unsigned int i;

    for (i = 0; i < group->count; i++) {
        Member *member = &group->members[i];
        Obj *o = member->o;

        if (o != skip) {
            float size = func_1D7428(o);
            Vec2 offset;
            float square;
            unsigned char still;

            SubtractXZ(&offset, &o->position, center);
            square = Dot(&offset, &offset);
            if (square <= (radius + size) * (radius + size)) {
                o->class_40->hit(o, damage, 2, 1, center, 0, source);
                hit = 1;
                still = IsWithin(force, 1.0e-5f);
                if (!still) {
                    Vec2 point;
                    Vec2 velocity;
                    float length = Sqrt(square);
                    float inverse = 1.0f / length;

                    Scale(&offset, &offset, inverse);
                    AddScaledXZ(&point, &o->position, &offset, -size);
                    if (direction)
                        MultiplyXZ(&velocity, force / member->body->mass, direction);
                    else
                        Multiply(&velocity, force / member->body->mass, &offset);
                    member->body->push(o, source, &velocity, &point, 0);
                }
            }
        }
    }
    return hit;
}
