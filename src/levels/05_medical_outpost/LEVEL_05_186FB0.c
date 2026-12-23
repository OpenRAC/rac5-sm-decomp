/* RAC5 role
 * Symbol: func_186FB0
 * Name: GetPredictedTargetPoint
 * Kind: descriptive
 * Subsystem: Bosses / Targeting
 * Confidence: high
 * Behavior: Computes where the boss should aim. It takes the hero's
 *   position, moves it 3 units along the hero's forward direction when the
 *   hero's speed is at least 0.01, lets func_082210 keep the point inside a
 *   volume and stores it with the fixed height 26.876. When asked it also
 *   returns the planar unit direction (zero for a distance near 0) and the
 *   planar distance from the object.
 * Evidence: D_00220E40 is the hero object used by many bodies, and
 *   func_082210 receives the volume of the object's configuration and the
 *   point. The caller at LEVEL_05:0x187BB0 uses the direction and distance to
 *   steer, the caller at LEVEL_05:0x187E68 only the point.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x186FB0; one complete USA placement
 */

/* LEVEL_05.REL:0x186FB0 */
typedef struct {
    float x, y;
} Vec2;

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

typedef struct {
    struct Volume084890 *volume;
} Links;

typedef struct {
    Matrix matrix;
    char pad40[0x14];
    Links *links;
} Object;

typedef struct {
    Matrix matrix;
    char pad040[0x230];
    float speed;
} Hero;

extern Hero D_00220E40;

extern float fabsf(float x);
extern float sqrtf(float x);
extern int func_082210(struct Volume084890 *volume, Vec4 *point);

static __inline__ void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Copy2(Vec2 *out, const Vec2 *in)
{
    out->x = in->x;
    out->y = in->y;
}

static __inline__ void PlanarOffset(Vec2 *out, const Vec4 *to, const Vec4 *from)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
}

static __inline__ float Length2(const Vec2 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y);
}

static __inline__ unsigned char IsZero(float value)
{
    if (!(fabsf(value) <= 0.00001f))
        return 0;
    return 1;
}

static __inline__ void Scale2(Vec2 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
}

void func_186FB0(Object *object, Vec3 *target, Vec2 *direction, float *distance)
{
    Hero *hero = &D_00220E40;
    Links *links = object->links;
    Vec4 point;
    Vec2 offset;

    Copy4(&point, &hero->matrix.position);
    if (hero->speed >= 0.01f) {
        point.x += hero->matrix.forward.x * 3.0f;
        point.z += hero->matrix.forward.z * 3.0f;
    }
    func_082210(links->volume, &point);
    target->x = point.x;
    target->z = point.z;
    target->y = 26.876f;
    if (direction) {
        float length;

        PlanarOffset(&offset, &point, &object->matrix.position);
        length = Length2(&offset);
        if (IsZero(length)) {
            direction->x = 0.0f;
            direction->y = 0.0f;
        } else {
            float inverse = 1.0f / length;

            Scale2(&offset, inverse);
            Copy2(direction, &offset);
        }
        if (distance)
            *distance = length;
    } else if (distance) {
        PlanarOffset(&offset, &point, &object->matrix.position);
        *distance = Length2(&offset);
    }
}
