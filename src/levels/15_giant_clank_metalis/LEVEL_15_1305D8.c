/* RAC5 role
 * Symbol: func_1305D8
 * Name: TestSphereAgainstOwnerMesh
 * Kind: descriptive
 * Subsystem: Collision / Sphere test
 * Confidence: high
 * Behavior: Tests a sphere against the object that contains this part. It
 *   takes the middle and the half size of the mesh's bounding box, moves the
 *   middle by the owner's transform and tests the sphere against that oriented
 *   box. When the box is touched, returns the result of the sphere test
 *   against the triangles of the mesh; otherwise returns 0.
 * Evidence: The body has the same steps and callees as LEVEL_15_0F9268:
 *   func_0EABF0 transforms a point, func_0E18B0 tests a point within a
 *   distance of an oriented box and func_0D7930 finds a contact with
 *   transformed triangles. The owner starts 0x5C bytes before the part. Which
 *   table calls the method is not established here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1305D8, LEVEL_21.REL + 0x1305D8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1305D8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 origin;
} Transform;

typedef struct {
    unsigned short flags;
    unsigned short field_02;
} __attribute__((packed)) Surface;

typedef struct {
    char pad00[0x34];
    Vec3 low;
    Vec3 high;
} Mesh;

typedef struct {
    Transform transform;
    char pad30[0x58 - 0x30];
    Mesh *mesh;
    char part[1];
} Owner;

extern void func_0EABF0(Vec3 *out, const Transform *transform, const Vec3 *v);
extern int func_0E18B0(float squared, const Vec3 *point, const Vec3 *center, const Vec3 *extent, const Vec3 *x, const Vec3 *y, const Vec3 *z, float scale);
extern unsigned char func_0D7930(float *radius_out, Vec3 *position_out, Vec3 *normal_out, Surface *surface_out, Vec3 *center,
                                 float radius, Mesh *mesh, Transform *transform, unsigned int excluded);

static __inline__ void Middle(Vec3 *out, const Vec3 *a, const Vec3 *b)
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

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ unsigned char Touch(Owner *owner, Vec3 *center, float radius, Vec3 *position, Vec3 *normal, Vec3 *middle)
{
    float distance;
    Mesh *mesh = owner->mesh;
    float squared = radius * radius;
    float scale = LengthSquared(&owner->transform.axis[2]);

    Middle(position, &mesh->low, &mesh->high);
    Subtract(normal, position, &mesh->low);
    func_0EABF0(middle, &owner->transform, position);
    if (!(unsigned char)func_0E18B0(squared, center, middle, normal, &owner->transform.axis[0], &owner->transform.axis[1],
                                     &owner->transform.axis[2], scale))
        return 0;
    return func_0D7930(&distance, position, normal, (Surface *)middle, center, radius, mesh, &owner->transform, 0);
}

unsigned char func_1305D8(char *part, Vec3 *center, float radius)
{
    Vec3 position;
    Vec3 normal;
    Vec3 middle;

    return Touch((Owner *)(part - 0x5C), center, radius, &position, &normal, &middle);
}
