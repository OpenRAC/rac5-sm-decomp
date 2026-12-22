/* RAC5 role
 * Symbol: func_18A178
 * Name: ActivateFloatingCamera
 * Kind: descriptive
 * Subsystem: Moby classes / FloatingCamera
 * Confidence: high
 * Behavior: Activation callback of a floating camera. It resolves the
 *   configuration offset and returns 0 when it is missing or has no duration.
 *   Otherwise it initializes the shared message set once, sets two flag bits,
 *   places the camera at the first point of its path, stores the path vector
 *   divided by the duration as its forward vector and builds the right and up
 *   vectors. It then clears its record, registers the collision box in the
 *   small or large region, enters state 0 through func_18ACB8 and returns 1.
 * Evidence: The class table names this slot FloatingCamera::activate.
 *   func_1CC228 fills D_003ADCD8 once under the guard D_0021CB0C, D_0022CE08
 *   is crossed with the forward vector, and func_088610 and func_09BC40 are
 *   the box and registration calls of the activation bodies. The two bytes set
 *   to 45 are not explained.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x18A178; one complete USA placement
 */

/* LEVEL_02.REL:0x18A178 */
typedef struct Actor Actor;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec3 first;
    float pad0c;
    Vec3 second;
    float pad1c;
} CameraPath;

typedef struct {
    char pad00[4];
    CameraPath *path;
    const float *duration;
} CameraConfig;

typedef union {
    unsigned int offset;
    CameraConfig *config;
} CameraReference;

typedef struct {
    char pad00[0xc];
    int flag_0c;
    int flag_10;
    int flag_14;
    char pad18[0x1c];
} ActorVariant;

typedef struct {
    char pad00[4];
    ActorVariant *variants;
    char pad08[0x37];
    unsigned char effect_class;
} ActorClass;

typedef struct FloatingCameraWork {
    struct FloatingCameraWork *next;
    char pad04[0xa];
    unsigned char kind;
    unsigned char region;
    Actor *actor;
    struct FloatingCameraWork **back;
    Vec3 origin;
    Vec3 delta;
    int timer_30;
    int timer_34;
    char pad38[8];
    unsigned char state_40;
    char pad41;
    unsigned short count_42;
} FloatingCameraWork;

struct Actor {
    Vec3 right;
    int right_0c;
    Vec3 up;
    int up_1c;
    Vec3 forward;
    char pad2c[4];
    Vec3 position;
    char pad3c[4];
    ActorClass *kind;
    unsigned char variant;
    unsigned char state;
    char pad46[0xe];
    CameraReference *reference;
    FloatingCameraWork *work;
    char pad5c[8];
    unsigned int flags;
    char pad68[0xe];
    unsigned char delay_76;
    unsigned char delay_77;
};

typedef struct {
    char bytes[0x68];
} BoundsRegion;

struct Set_1CC228;
extern unsigned char D_0021CB0C;
extern char *D_0021BD54;
extern char D_003ADCD8[];
extern char D_003ADD10[];
extern struct Set_1CC228 D_00238778;
extern Vec3 D_0022CE08;
extern BoundsRegion D_00246BF8[];

extern float sqrtf(float);
extern void func_1CC228(char *, char *, struct Set_1CC228 *);
extern int func_088610(void *, void *, void *);
extern void func_09BC40(BoundsRegion *, FloatingCameraWork *, Vec4 *, Vec4 *, unsigned int);
extern void func_18ACB8(Actor *, int state);

static __inline__ int Resolve(CameraReference *reference)
{
    unsigned int offset = reference->offset;

    if (offset == 0)
        return 0;
    reference->config = (CameraConfig *)(D_0021BD54 + offset);
    return 1;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(Vec3 *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec3 *vector)
{
    float square;
    float inverse;

    square = Dot(vector, vector);
    if (!(square < 2.384185791015625e-07f)) {
        inverse = 1.0f / Sqrt(square);
        Scale(vector, inverse);
    }
}

static __inline__ void FaceAlong(Actor *actor)
{
    Cross(&actor->right, &D_0022CE08, &actor->forward);
    actor->right_0c = 0;
    Normalize(&actor->right);
    Cross(&actor->up, &actor->forward, &actor->right);
    actor->up_1c = 0;
}

static __inline__ int IsFar(const Vec4 *lo, const Vec4 *hi)
{
    float dx = hi->x - lo->x;
    float dz = hi->z - lo->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Register(Actor *actor, FloatingCameraWork *work)
{
    ActorVariant *variant;
    unsigned int base;
    unsigned int plain;
    unsigned int flags;
    unsigned int mask;
    unsigned int region;
    Vec4 lo;
    Vec4 hi;

    base = actor->flags & 0x1420;
    variant = &actor->kind->variants[actor->variant];
    plain = base | 1;
    flags = base | 0x81;
    if (variant->flag_0c == 0)
        flags = plain;
    if (variant->flag_10 != 0)
        flags |= 0x100;
    if (variant->flag_14 != 0)
        flags |= 0x200;
    if (actor->kind->effect_class == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    mask = flags | 0x10;
    if (func_088610(&lo, &hi, work->actor)) {
        region = IsFar(&lo, &hi);
        work->region = region;
        func_09BC40(&D_00246BF8[region], work, &lo, &hi, mask);
    }
}

int func_18A178(Actor *actor)
{
    CameraReference *reference;
    FloatingCameraWork *work;
    CameraConfig *config;

    reference = actor->reference;
    work = actor->work;
    if (!Resolve(reference))
        return 0;
    config = reference->config;
    if (config->duration == 0)
        return 0;
    if (!D_0021CB0C) {
        D_0021CB0C = 1;
        func_1CC228(D_003ADCD8, D_003ADD10, &D_00238778);
    }
    actor->flags |= 0x1001400;
    actor->delay_76 = 45;
    actor->delay_77 = 45;
    Set(&work->delta, 0.0f, 0.0f, 0.0f);
    Copy(&actor->position, &config->path->first);
    Copy(&work->origin, &config->path->first);
    Subtract(&actor->forward, &config->path->second, &config->path->first);
    Scale(&actor->forward, 1.0f / *config->duration);
    FaceAlong(actor);
    work->kind = 2;
    work->state_40 = 0;
    work->timer_34 = 0;
    work->timer_30 = 0;
    work->count_42 = 0;
    work->actor = actor;
    work->back = 0;
    work->next = 0;
    Register(actor, work);
    actor->state = 0xFF;
    func_18ACB8(actor, 0);
    return 1;
}
