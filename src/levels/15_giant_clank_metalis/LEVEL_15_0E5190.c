/* RAC5 role
 * Symbol: func_0E5190
 * Name: CollideParabolaWithBox
 * Kind: descriptive
 * Subsystem: Collision / Primitives
 * Confidence: high
 * Behavior: Finds when a sphere that moves along a parabola first touches an
 *   oriented box. It takes start, velocity and acceleration into the space of
 *   the box frame, tests the parabola against the box grown by the radius, and
 *   on a hit writes the time, the contact point and the unit normal and
 *   returns 1. Without a hit it returns 0 and writes nothing.
 * Evidence: func_0E4E18 intersects a parabola with an axis-aligned box,
 *   func_0EAA88 transforms a point by the frame and func_0EA9E0 a direction.
 *   D_0016C608 is the fallback normal when the length is almost zero. The same
 *   function in OpenRAC/rac-sac-decomp is named CollideParabolaWithBox.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0E5190, LEVEL_21.REL + 0x0E5190; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0E5190 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

extern const Vec3 D_0016C608;

extern void *memset(void *p, int value, unsigned int size);
extern float sqrtf(float x);
extern int func_0E4E18(float *time, const Vec3 *start, const Vec3 *speed, const Vec3 *accel, const Vec3 *center, const Vec3 *extent, float limit);
extern void func_0EA9E0(Vec3 *out, const Matrix *frame, const Vec3 *v);
extern void func_0EAA88(Vec3 *out, const Matrix *frame, const Vec3 *v);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void ToLocal(Vec3 *out, const Matrix *frame, const Vec3 *v, float scale)
{
    out->x = Dot(v, (const Vec3 *)&frame->right) * scale;
    out->y = Dot(v, (const Vec3 *)&frame->up) * scale;
    out->z = Dot(v, (const Vec3 *)&frame->forward) * scale;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void NormalizeOr(Vec3 *v, const Vec3 *fallback)
{
    float square = Dot(v, v);

    if (square < 2.3841858e-07f) {
        Copy(v, fallback);
    } else {
        float scale = 1.0f / Sqrt(square);

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

int func_0E5190(float *time, Vec3 *point, Vec3 *normal, const Vec3 *start, const Vec3 *speed, const Vec3 *accel,
                const Vec3 *center, const Vec3 *extent, float radius, float limit, const Matrix *frame)
{
    Vec3 offset;
    Vec3 local_start;
    Vec3 local_speed;
    Vec3 local_accel;
    Vec3 grown;
    Vec3 hit;
    Vec3 side;
    Vec3 contact;
    float t;
    float half;
    float edge;
    float scale;

    scale = 1.0f / Sqrt(Dot((const Vec3 *)&frame->right, (const Vec3 *)&frame->right));
    scale *= scale;
    Sub(&offset, start, (const Vec3 *)&frame->position);
    ToLocal(&local_start, frame, &offset, scale);
    ToLocal(&local_speed, frame, speed, scale);
    ToLocal(&local_accel, frame, accel, scale);
    grown.x = extent->x + radius;
    grown.y = extent->y + radius;
    grown.z = extent->z + radius;
    if (!func_0E4E18(&t, &local_start, &local_speed, &local_accel, center, &grown, limit))
        return 0;
    half = t * 0.5f * t;
    AddScaled(&hit, &local_start, &local_speed, t);
    AddScaled(&hit, &hit, &local_accel, half);
    memset(&side, 0, sizeof(side));
    edge = grown.x - 0.015625f;
    if (hit.x > edge)
        side.x = 1.0f;
    else if (hit.x < -edge)
        side.x = -1.0f;
    edge = grown.y - 0.015625f;
    if (hit.y > edge)
        side.y = 1.0f;
    else if (hit.y < -edge)
        side.y = -1.0f;
    edge = grown.z - 0.015625f;
    if (hit.z > edge)
        side.z = 1.0f;
    else if (hit.z < -edge)
        side.z = -1.0f;
    contact.x = hit.x - side.x * radius;
    contact.y = hit.y - side.y * radius;
    contact.z = hit.z - side.z * radius;
    func_0EAA88(point, frame, &contact);
    func_0EA9E0(normal, frame, &side);
    NormalizeOr(normal, &D_0016C608);
    *time = t;
    return 1;
}
