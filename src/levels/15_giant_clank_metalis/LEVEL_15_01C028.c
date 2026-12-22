/* RAC5 role
 * Symbol: func_01C028
 * Name: SweepSphereAgainstShapes
 * Kind: descriptive
 * Subsystem: Collision / Swept shapes
 * Confidence: high
 * Behavior: Moves a sphere along a path with constant acceleration against
 *   an array of shapes placed by an object matrix. Kinds 0, 4 and 5 are tested
 *   by their own function and each contact shortens the time that is still
 *   searched. When something was touched the time, the contact point and the
 *   surface direction are written through the three result pointers and 1 is
 *   returned, otherwise 0.
 * Evidence: func_0EAA88 puts the shape center through the matrix,
 *   func_0E3C18 and func_0E3F98 solve for a sphere and for a capsule along
 *   D_0016C608, and the scale is the length of the first matrix row. The
 *   caller at LEVEL_01:0x021B10 passes the shapes and their count from the
 *   model part. What shape kind 5 is, is only known from its call of
 *   func_0E5190 with two parts of the data.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01C028, LEVEL_21.REL + 0x01C028; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x01C028 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    Vec3 center;
    float w0C;
    float radius;
    float height;
    char pad18[0xC];
} ShapeData;

typedef struct {
    int kind;
    ShapeData data;
} Shape;

extern Vec3 D_0016C608;

extern float sqrtf(float x);
extern void func_0EAA88(Vec3 *out, const Matrix *m, const Vec3 *v);
extern int func_0E3C18(float *time, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel, float duration, const Vec3 *center, float radius);
extern int func_0E3F98(float *time, float *height, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel, float duration, const Vec3 *base,
                       const Vec3 *axis, float length, float radius);
extern int func_0E5190(float *time, Vec3 *point, Vec3 *normal, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel, float radius,
                       float duration, const Vec3 *center, const float *size, const Matrix *m);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Sub(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void Scale(Vec3 *o, float k, const Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static inline void AddScaled(Vec3 *o, const Vec3 *a, const Vec3 *d, float k)
{
    o->x = a->x + d->x * k;
    o->y = a->y + d->y * k;
    o->z = a->z + d->z * k;
}

static inline void Set(Vec3 *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void PositionAt(Vec3 *o, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel, float t)
{
    AddScaled(o, start, velocity, t);
    AddScaled(o, o, accel, t * 0.5f * t);
}

int func_01C028(float *time, Vec3 *point, Vec3 *normal, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel, const Shape *shapes, int count,
                const Matrix *object, float radius, float duration)
{
    Vec3 contact;
    Vec3 direction;
    Vec3 center;
    Vec3 position;
    Vec3 offset;
    const Shape *end;
    const ShapeData *data;
    float square;
    int found;

    end = shapes + count;
    square = object->m[0] * object->m[0] + object->m[1] * object->m[1] + object->m[2] * object->m[2];
    found = 0;
    for (; shapes != end; shapes++) {
        switch (shapes->kind) {
        case 0: {
            float t;
            float size;
            float reach;

            data = &shapes->data;
            size = data->radius * Sqrt(square);
            func_0EAA88(&center, object, &data->center);
            reach = size + radius;
            if (func_0E3C18(&t, start, velocity, accel, duration, &center, reach)) {
                found = 1;
                duration = t;
                PositionAt(&position, start, velocity, accel, duration);
                Sub(&offset, &position, &center);
                Scale(&direction, 1.0f / reach, &offset);
                AddScaled(&contact, &center, &direction, size);
            }
            break;
        }
        case 4: {
            float t;
            float height;
            float scale;
            float size;
            float length;

            data = &shapes->data;
            scale = Sqrt(square);
            size = data->radius * scale;
            length = data->height * scale;
            func_0EAA88(&center, object, &data->center);
            if (func_0E3F98(&t, &height, start, velocity, accel, duration, &center, &D_0016C608, length, size)) {
                Vec3 base;
                Vec3 delta;

                found = 1;
                duration = t;
                PositionAt(&position, start, velocity, accel, duration);
                base = center;
                base.y += height;
                Sub(&delta, &position, &base);
                Scale(&direction, 1.0f / Sqrt(Dot(&delta, &delta)), &delta);
                AddScaled(&contact, &base, &direction, size);
            }
            break;
        }
        case 5: {
            float t;

            if (func_0E5190(&t, &contact, &direction, start, velocity, accel, radius, duration, &shapes->data.center, &shapes->data.radius, object)) {
                duration = t;
                found = 1;
            }
            break;
        }
        }
    }
    if (found) {
        *time = duration;
        *point = contact;
        *normal = direction;
    }
    return found;
}
