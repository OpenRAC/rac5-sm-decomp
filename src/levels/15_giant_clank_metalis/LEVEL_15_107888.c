/* RAC5 role
 * Symbol: func_107888
 * Name: UpdateGuidedFlyer
 * Kind: inferred
 * Subsystem: Moby / Projectile flight
 * Confidence: medium
 * Behavior: Moves a guided flying object for one frame. It advances the
 *   distance of its target point along the path vector, aims at that point in
 *   the space of D_002F3D98, eases the forward axis toward the aim with
 *   func_0E5BB8, completes the other two axes, raises the speed up to a limit
 *   and moves the position along the forward axis. It writes a spin value
 *   proportional to the speed, builds the world, translated and scaled
 *   matrices, and when the timer runs out or a flag bit is missing it clears
 *   the active word and sets the mode byte to 1.
 * Evidence: The callees are the vector and matrix functions used by the
 *   accepted siblings of this level: func_0EB9C8 completes the axes as in
 *   LEVEL_15_102428, func_0EC3A0 multiplies, func_0EC9F8 translates by
 *   D_0016FC58 and func_0ECD00 scales by D_002ED9A8. What the object is in the
 *   level is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x107888, LEVEL_21.REL + 0x107888; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x107888 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
} Matrix;

typedef struct {
    char pad00[0x18];
    float max_speed;
    float acceleration;
    char pad20[0x10];
    float path_step;
    char pad34[4];
    float spin_scale;
} Config;

typedef struct {
    char pad00[8];
    unsigned char mode;
    char pad09;
    unsigned char flags;
    char pad0B;
    Vec3 path;
    float distance;
    float speed;
    float timer;
    char pad24[0x18];
    Matrix frame;
    Matrix local;
    Matrix world;
    Matrix translated;
    Matrix scaled;
    char pad12C[0x128];
    Vec3 aim;
    float size;
    char pad264[8];
    int active;
    char pad270[4];
    float turn[3];
    char pad280[0x1B0];
    Config *config;
    char pad434[0x148];
    float spin;
} Flyer;

extern Matrix D_002F3D98;
extern Vec3 D_0016FC58;
extern float D_002ED188;
extern float D_002ED9A8;

extern float sqrtf(float x);
extern void func_0EABF0(Vec3 *out, Matrix *m, Vec3 *in);
extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void func_0EC3A0(Matrix *out, Matrix *a, Matrix *b);
extern void func_0ECE10(int flag, Matrix *m, float x, float y, float z);
extern void func_0EC9F8(Matrix *out, void *unused, const Matrix *in, float x, float y, float z);
extern void func_0ECD00(Matrix *out, void *unused, const Matrix *in, float x, float y, float z);

static __inline__ void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ void Normalize(Vec3 *d, const Vec3 *a)
{
    float square = Dot(a, a);

    if (square < 2.384185791015625e-07f)
        return;
    Scale(d, a, 1.0f / sqrtf(square));
}

/* Completes a frame from its forward and up vectors. */
static __inline__ void SetAxes(Matrix *frame, Vec3 *forward, Vec3 *up)
{
    func_0EB9C8(&frame->right, &frame->up, forward, up, &frame->right);
    Copy(&frame->forward, forward);
}

void func_107888(Flyer *f)
{
    Config *config = f->config;
    Matrix *world = &D_002F3D98;
    Vec3 path;
    Vec3 target;
    Vec3 delta;
    float distance;
    float size;

    distance = f->distance + config->path_step;
    f->distance = distance;
    Scale(&path, &f->path, distance);
    func_0EABF0(&target, world, &path);
    Sub(&delta, &target, &f->world.pos);
    Normalize(&f->aim, &delta);
    func_0E5BB8(&f->frame.forward, f->turn, &f->aim, 0.033333335f, D_002ED188);
    SetAxes(&f->frame, &f->frame.forward, &world->up);
    f->speed = Min(f->speed + config->acceleration, config->max_speed);
    AddScaled(&f->frame.pos, &f->frame.pos, &f->frame.forward, f->speed);
    f->spin = f->speed * config->spin_scale * 0.5f;
    func_0EC3A0(&f->world, &f->local, &f->frame);
    size = f->size;
    func_0ECE10(0, &f->world, size, size, size);
    func_0EC9F8(&f->translated, 0, &f->world, D_0016FC58.x, D_0016FC58.y, D_0016FC58.z);
    size = D_002ED9A8;
    func_0ECD00(&f->scaled, 0, &f->translated, size, size, size);
    f->timer -= 1.0f;
    if (!(f->flags & 2) || f->timer < 0.0f) {
        f->active = 0;
        f->mode = 1;
    }
}
