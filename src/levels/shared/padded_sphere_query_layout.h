typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 vector;
    float reserved;
} Axis;

typedef struct {
    Axis axis[3];
    Vec3 origin;
} Transform;

typedef struct __attribute__((packed)) {
    unsigned short flags;
    unsigned short field_02;
} Surface;

typedef struct {
    unsigned char unknown_00[8];
    Vec3 normal;
    float constant;
} PlanePrefix;

typedef struct {
    Vec3 normal;
    float constant;
} Plane;

typedef struct {
    PlanePrefix face;
    Plane edge[3];
    Surface surface;
} Triangle;

typedef struct {
    unsigned char unknown_00[4];
    unsigned int count;
    int field_08;
    Triangle *triangles;
    unsigned char unknown_10[0x24];
    Vec3 low, high;
} Box;

extern float sqrtf(float);
extern void TRANSFORM_CONTACT_POINT(float *, float *, float *);
extern void TRANSFORM_CONTACT_NORMAL(Vec3 *, float *, Vec3 *);

static __inline__ float dot(Vec3 *v, Vec3 *axis)
{
    return v->x * axis->x + v->y * axis->y + v->z * axis->z;
}

static __inline__ void subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void scale(Vec3 *v, float factor)
{
    v->x *= factor;
    v->y *= factor;
    v->z *= factor;
}

extern int TEST_LOCAL_TRIANGLE(Vec3 *, Triangle *, int, float *, float);
