/* LEVEL_15/21:0x10BB20 chooses a heading and builds its orientation. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
} Mat3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    char pad00[0x1C];
    float lo, hi, duration;
} Config;

typedef struct {
    char pad00[8];
    Vec3 heading;
    float phase, duration;
    char pad1C[0x1EC];
    Quat orientation;
    char pad218[0x18];
    Config *config;
    char pad234[0x74];
    float fade;
} Object;

extern Mat3 D_002F3D68;
extern int rand(void);
extern float floorf(float);
extern float cosf(float);
extern float sqrtf(float);
extern void func_0EA938(Vec3 *, Mat3 *, Vec3 *);
extern void func_10B2B8(Mat3 *, Vec3 *);
extern void func_0E8A98(void *, void *);

static __inline__ void Normalize(Vec3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

void func_10BB20(Object *object)
{
    Mat3 *world = &D_002F3D68;
    Config *config = object->config;
    Vec3 heading;
    Mat3 orientation;
    float lo = config->lo;
    float span = config->hi - lo;
    float angle = lo + span * ((float)rand() * 4.656612873077393e-10f);
    float cosine, sine;

    angle -= floorf(angle * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    heading.x = sine * 40.0f;
    heading.y = cosine * 40.0f;
    heading.z = 0.0f;
    func_0EA938(&object->heading, world, &heading);
    Normalize(&object->heading);
    object->phase = 0.0f;
    object->duration = config->duration;
    object->fade = 0.0f;
    func_10B2B8(&orientation, &object->heading);
    func_0E8A98(&object->orientation, &orientation);
}
