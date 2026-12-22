/* RAC5 role
 * Symbol: func_103D18
 * Name: TestSphereAgainstModel
 * Kind: descriptive
 * Subsystem: Collision / Sphere test
 * Confidence: high
 * Behavior: Builds the center and half extents of the box of a shared
 *   collision model, moves the center into world space with the transform of
 *   the object and tests the given sphere against that oriented box. When the
 *   box is missed it returns 0; otherwise it returns the result of the sphere
 *   test against the triangles of the model. The contact data is not kept.
 * Evidence: func_0E18B0 tests a point within a distance of an oriented box
 *   and func_0D7930 finds a sphere contact against transformed triangles;
 *   LEVEL_15:0F9268 does the same with a model stored in its object. The input
 *   points at a part 0x368 bytes into the object and D_002EDA40 holds the
 *   shared model.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x103D18, LEVEL_21.REL + 0x103D18; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x103D18 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Transform;

typedef struct {
    unsigned short flags;
    unsigned short field_02;
} __attribute__((packed)) Surface;

typedef struct {
    char pad_00[0x34];
    Vec3 low;
    Vec3 high;
} Model;

typedef struct {
    Transform transform;
    char pad_30[0x368 - 0x30];
    int collider;
} Object;

extern const Model *D_002EDA40;

extern void func_0EABF0(Vec3 *out, const Transform *transform, const Vec3 *in);
extern int func_0E18B0(float radius_squared, const Vec3 *point, const Vec3 *center, const Vec3 *extent, const Vec3 *right, const Vec3 *up, const Vec3 *forward, float scale_squared);
extern unsigned char func_0D7930(float *distance, Vec3 *position, Vec3 *normal, Surface *surface, const Vec3 *center, float radius, const Model *model, const Transform *transform, unsigned int excluded);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Average(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = (a->x + b->x) * 0.5f;
    float y = (a->y + b->y) * 0.5f;
    float z = (a->z + b->z) * 0.5f;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ unsigned char TouchesBox(const Model *model, const Transform *transform, const Vec3 *point, float radius)
{
    Vec3 center;
    Vec3 extent;
    Vec3 world;
    float radius_squared = radius * radius;
    float scale_squared = Dot(&transform->forward, &transform->forward);

    Average(&center, &model->low, &model->high);
    Subtract(&extent, &center, &model->low);
    func_0EABF0(&world, transform, &center);
    return func_0E18B0(radius_squared, point, &world, &extent, &transform->right, &transform->up, &transform->forward, scale_squared);
}

static __inline__ unsigned char TouchesModel(const Model *model, const Transform *transform, const Vec3 *point, float radius)
{
    Vec3 position;
    Vec3 normal;
    Surface surface;
    float distance;

    return func_0D7930(&distance, &position, &normal, &surface, point, radius, model, transform, 0);
}

static __inline__ unsigned char Touches(const Model *model, const Transform *transform, const Vec3 *point, float radius)
{
    if (!TouchesBox(model, transform, point, radius))
        return 0;
    return TouchesModel(model, transform, point, radius);
}

unsigned char func_103D18(int *collider, const Vec3 *point, float radius)
{
    const Object *object = (const Object *)((char *)collider - 0x368);
    const Model *model = D_002EDA40;

    return Touches(model, &object->transform, point, radius);
}
