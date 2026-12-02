/* USA LEVEL_02.REL:0x18A178, 1040-byte body.
 * gnu-ee-trial-divpad-blockmove and SN link give 1024 bytes and 253
 * differing words from +0x4.
 * Recover the three path buffer producers before revisiting the vector
 * transfer form and the branch into the named sqrtf fallback.
 */
typedef struct Actor Actor;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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
extern void func_09BC40(BoundsRegion *, FloatingCameraWork *, float *, float *, unsigned int);
extern void func_18ACB8(Actor *, int state);

static __inline__ void copy3(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void subtract3(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void cross3(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void scale3(Vec3 *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}

int func_18A178(Actor *actor)
{
    CameraReference *reference = actor->reference;
    FloatingCameraWork *work = actor->work;
    CameraConfig *config;
    ActorVariant *variant;
    unsigned int base;
    unsigned int flags;
    unsigned int offset;
    float right_length_squared;
    int region;
    float lo[4];
    float hi[4];

    offset = reference->offset;
    if (offset == 0)
        return 0;
    reference->config = (CameraConfig *)(D_0021BD54 + offset);
    config = reference->config;
    if (config->duration == 0)
        return 0;
    if (!D_0021CB0C) {
        D_0021CB0C = 1;
        func_1CC228(D_003ADCD8, D_003ADD10, &D_00238778);
    }
    actor->flags |= 0x1001400;
    actor->delay_77 = 45;
    actor->delay_76 = 45;
    work->delta.x = 0.0f;
    work->delta.z = 0.0f;
    work->delta.y = 0.0f;
    copy3(&actor->position, &config->path->first);
    copy3(&work->origin, &config->path->first);
    subtract3(&actor->forward, &config->path->second, &config->path->first);
    scale3(&actor->forward, 1.0f / *config->duration);
    cross3(&actor->right, &D_0022CE08, &actor->forward);
    actor->right_0c = 0;
    right_length_squared = actor->right.x * actor->right.x
                         + actor->right.y * actor->right.y
                         + actor->right.z * actor->right.z;
    if (!(right_length_squared < 2.384185791015625e-07f))
        scale3(&actor->right, 1.0f / sqrtf(right_length_squared));
    cross3(&actor->up, &actor->forward, &actor->right);
    actor->up_1c = 0;

    work->kind = 2;
    work->state_40 = 0;
    work->timer_34 = 0;
    work->timer_30 = 0;
    work->count_42 = 0;
    work->actor = actor;
    work->back = 0;
    work->next = 0;
    variant = &actor->kind->variants[actor->variant];
    base = actor->flags & 0x1420;
    flags = base | 0x81;
    if (variant->flag_0c == 0)
        flags = base | 1;
    if (variant->flag_10 != 0)
        flags |= 0x100;
    if (variant->flag_14 != 0)
        flags |= 0x200;
    if (actor->kind->effect_class == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_088610(lo, hi, actor)) {
        float dx = hi[0] - lo[0];
        float dz = hi[2] - lo[2];

        region = dx > 8.0f || dz > 8.0f;
        work->region = region;
        func_09BC40(&D_00246BF8[region], work, lo, hi, flags | 0x10);
    }
    actor->state = 0xff;
    func_18ACB8(actor, 0);
    return 1;
}
