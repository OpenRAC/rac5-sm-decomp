/* RAC5 role
 * Symbol: func_0702F0
 * Name: FindThrowLanding
 * Kind: inferred
 * Subsystem: Player / Throw targeting
 * Confidence: medium
 * Behavior: Finds where a thrown object would land. In the straight mode it
 *   tests one segment from the basis position along its forward axis, or along
 *   a leaning direction when the owner is tilted too far. In the arc mode it
 *   computes the fall time from height and gravity, tests the segment to the
 *   highest estimate, then the next segment of the arc, and at last a segment
 *   straight down. The first contact is passed on with its point and the
 *   result of that call is returned; without a contact it returns 0.
 * Evidence: func_021640 is the segment test that returns a distance and a
 *   contact, func_12C1D8 transforms the settings offset by the owner model,
 *   and func_0709E8 receives the contact point. The last argument, 0 in the
 *   known caller, is not read. The names of the settings fields come from the
 *   formulas that use them. What the key argument selects is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0702F0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0702F0 */
typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad000[0x59C];
    Matrix *model;
} Owner;

typedef struct { Owner *owner; } State;

typedef struct {
    char pad00[0x58];
    State *state;
} Object;

typedef struct {
    Vec3 offset;
    float drop;
    float gravity;
    float speed;
    float reach;
    float lean;
    float raise;
} Throw;

typedef struct {
    Vec3 normal;
    short part;
    short flags;
    void *object;
    int kind;
} Contact;

extern float sqrtf(float);
extern void func_12C1D8(Vec3 *, const Matrix *, const Vec3 *);
extern int func_021640(float, float *, Contact *, const Vec3 *, const Vec3 *, u32, u32, u32);
extern int func_0709E8(Object *, Vec3 *, Contact *, float *, void *, const Throw *, int);

/* Vectors of the two tests, which never run together. */
typedef union {
    struct {
        Vec3 side;
        int pad0C;
        Vec3 facing;
        int pad1C;
        Vec3 start;
        int pad2C;
        Vec3 direction;
        int pad3C;
        Contact contact;
        int pad58[2];
        Vec3 point;
    } straight;
    struct {
        Vec3 start;
        int pad0C;
        Vec3 direction;
        int pad1C;
        Vec3 end;
        int pad2C;
        Contact contact;
    } arc;
} Work;

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Dot(const Vec4 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Cross(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Cross3(Vec3 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Copy(Vec3 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Copy3(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Negate(Vec3 *out, const Vec4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static inline void Scaled3(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static inline void Scaled(Vec3 *out, const Vec4 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static inline void Advance(Vec3 *v, const Vec4 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline void AddScaled4(Vec3 *out, const Vec3 *a, const Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Normalize(Vec3 *v)
{
    float d = LengthSquared(v);
    float length;
    float scale;

    if (d < 2.3841858e-07f)
        return 0.0f;
    length = Sqrt(d);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

int func_0702F0(Object *object, const Matrix *basis, int straight, float *out, void *target, const Throw *settings, int key, int unused)
{
    Owner *owner = object->state->owner;
    const Matrix *model = owner->model;
    Work work;
    Vec3 next;
    Vec3 point;
    float distance;
    float arc_distance;

    if (straight) {
        float front;
        float lean;

        Cross(&work.straight.side, &basis->right, &model->up);
        lean = Dot(&basis->forward, &work.straight.side);
        Cross3(&work.straight.facing, &basis->forward, &work.straight.side);
        front = Dot(&basis->right, &work.straight.facing);
        Copy(&work.straight.start, &basis->position);
        if (front >= 0.0f || lean > settings->lean) {
            Scaled3(&work.straight.direction, &work.straight.side, settings->lean);
            Advance(&work.straight.direction, &model->up, settings->raise);
        } else {
            Copy(&work.straight.direction, &basis->forward);
        }
        if (func_021640(15.0f, &distance, &work.straight.contact, &work.straight.start, &work.straight.direction, 0x78, 0, 0)) {
            AddScaled(&work.straight.point, &work.straight.start, &work.straight.direction, distance);
            return func_0709E8(object, &work.straight.point, &work.straight.contact, out, target, settings, 0);
        }
    } else {
        float height = settings->offset.y * settings->drop;
        float time = sqrtf(height * 2.0f / settings->gravity);
        float length;

        func_12C1D8(&work.arc.start, owner->model, &settings->offset);
        Scaled(&work.arc.direction, &basis->forward, settings->speed * time);
        Advance(&work.arc.direction, &basis->up, -height);
        Add(&work.arc.end, &work.arc.start, &work.arc.direction);
        length = Normalize(&work.arc.direction);
        if (func_021640(length, &arc_distance, &work.arc.contact, &work.arc.start, &work.arc.direction, 0x78, 0, 0)) {
            AddScaled(&next, &work.arc.start, &work.arc.direction, arc_distance);
            return func_0709E8(object, &next, &work.arc.contact, out, target, settings, key);
        } else {
            float total;

            total = time * 2.0f;
            AddScaled4(&next, &work.arc.start, &basis->up, settings->gravity * -0.5f * (total * total));
            Advance(&next, &basis->forward, settings->speed * total);
            Copy3(&work.arc.start, &work.arc.end);
            Sub(&work.arc.direction, &next, &work.arc.start);
            length = Normalize(&work.arc.direction);
            if (func_021640(length, &arc_distance, &work.arc.contact, &work.arc.start, &work.arc.direction, 0x78, 0, 0)) {
                AddScaled(&point, &work.arc.start, &work.arc.direction, arc_distance);
                return func_0709E8(object, &point, &work.arc.contact, out, target, settings, 0);
            }
            Negate(&work.arc.direction, &basis->up);
            if (func_021640(5.0f, &arc_distance, &work.arc.contact, &next, &work.arc.direction, 0x78, 0, 0)) {
                AddScaled(&point, &next, &work.arc.direction, arc_distance);
                return func_0709E8(object, &point, &work.arc.contact, out, target, settings, 0);
            }
        }
    }
    return 0;
}
