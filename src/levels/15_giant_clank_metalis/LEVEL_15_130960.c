/* RAC5 role
 * Symbol: func_130960
 * Name: CollideSphereWithObject
 * Kind: descriptive
 * Subsystem: Collision / Sphere contact
 * Confidence: high
 * Behavior: Takes a pointer to the collider part of an object, a sphere
 *   centre and a radius. It derives the middle and half extents of the object
 *   box, transforms the middle into the world and returns 0 when the sphere
 *   does not reach the oriented box. Otherwise it returns the result of the
 *   triangle test, which writes the contact distance, position and normal to
 *   the three output pointers.
 * Evidence: The collider lies 0x5C bytes into the object, whose transform is
 *   at offset 0 and box pointer at 0x58. func_0E18B0 tests a point against an
 *   oriented box and func_0D7930 finds a sphere contact against a transformed
 *   set of triangles. The surface record of the contact is discarded here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x130960, LEVEL_21.REL + 0x130960; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x130960 */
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
} Surface;

typedef struct {
    char pad_00[0x34];
    Vec3 low;
    Vec3 high;
} Box;

typedef struct {
    Transform transform;
    char pad_30[0x28];
    Box *box;
    int collider;
} Obj;

extern void func_0EABF0(float *out, float *m, float *v);
extern int func_0E18B0(float *p, float r, float *c, float *e, float *ax, float *ay, float *az, float s);
extern unsigned char func_0D7930(float *radius_out, Vec3 *position_out, Vec3 *normal_out, Surface *surface_out,
                                 Vec3 *center, float radius, Box *box, Transform *m, unsigned int excluded);

static __inline__ void Middle3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    float x = (a->x + b->x) * 0.5f;
    float y = (a->y + b->y) * 0.5f;
    float z = (a->z + b->z) * 0.5f;

    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Dot3(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ unsigned char TouchesBox(Transform *m, Box *box, Vec3 *center, float radius)
{
    Vec3 middle;
    Vec3 half;
    Vec3 world;
    float radius2;
    float scale2;

    radius2 = radius * radius;
    scale2 = Dot3(&m->axis[2], &m->axis[2]);
    Middle3(&middle, &box->low, &box->high);
    Sub3(&half, &middle, &box->low);
    func_0EABF0(&world.x, &m->axis[0].x, &middle.x);
    return func_0E18B0(&center->x, radius2, &world.x, &half.x, &m->axis[0].x, &m->axis[1].x, &m->axis[2].x, scale2);
}

static __inline__ unsigned char SphereContact(float *radius_out, Vec3 *position_out, Vec3 *normal_out, Transform *m,
                                              Box *box, Vec3 *center, float radius)
{
    if (!TouchesBox(m, box, center, radius)) {
        return 0;
    } else {
        Surface surface;

        return func_0D7930(radius_out, position_out, normal_out, &surface, center, radius, box, m, 0);
    }
}

unsigned char func_130960(float *radius_out, Vec3 *position_out, Vec3 *normal_out, int *collider, Vec3 *center, float radius)
{
    Obj *o = (Obj *)((char *)collider - 0x5C);

    return SphereContact(radius_out, position_out, normal_out, &o->transform, o->box, center, radius);
}
