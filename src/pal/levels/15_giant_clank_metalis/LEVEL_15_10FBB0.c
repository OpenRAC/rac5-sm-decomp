/* RAC5 role
 * Symbol: func_10FBB0
 * Name: UpdateHomingProjectile
 * Kind: inferred
 * Subsystem: Moby / Projectile flight
 * Confidence: medium
 * Behavior: Moves a homing flying object for one frame. It takes the
 *   direction from its position to its aim point, eases the forward axis
 *   toward it, completes the other two axes, raises the speed up to a limit
 *   and moves the position along the forward axis. It writes a length
 *   proportional to the speed, builds the two scaled world transforms, and
 *   when the timer runs out or an event bit is missing it clears the active
 *   word and sets the state byte to 1.
 * Evidence: func_0E5BB8 eases one vector toward another with a stored state,
 *   func_0EB9C8 completes the axes as in the accepted LEVEL_15_102428,
 *   func_0EC3A0 and func_0ECE10 build and scale the transforms.
 *   LEVEL_15:0x10F728 has the same steps with another way to aim. What the
 *   object is in the level is not known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x110E80
 */

/* LEVEL_15.REL:0x110E80 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x34];
    float maxSpeed;
    float acceleration;
    char pad_3C[0x10];
    float stretch;
} Config;

typedef struct {
    char pad_00[8];
    unsigned char done;
    char pad_09;
    unsigned char flags;
    char pad_0B[0xD];
    float speed;
    float time;
    Vec3 aim;
    char pad_2C[0x10];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    float parent[12];
    float world[12];
    float tip[12];
    char pad_FC[0x128];
    Vec3 targetForward;
    float scale;
    char pad_234[4];
    int word_238;
    float smoothing;
    char pad_240[0x94];
    Config *config;
    char pad_2D8[0xE0];
    float length;
} Actor;

extern Vec3 D_002F3D98[];
extern Vec3 D_001700A8;
extern float D_002EFE48;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float step, float damping);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void func_0EC3A0(float *out, float *a, float *b);
extern void func_0ECE10(int flag, float *basis, float x, float y, float z);
extern void func_0EC9F8(float *out, void *unused, const float *in, float x, float y, float z);

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void NormalizeTo(Vec3 *d, const Vec3 *v)
{
    float length;
    float scale;

    length = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length < 2.384185791015625e-07f) {
        return;
    }
    length = sqrtf(length);
    scale = 1.0f / length;
    d->x = scale * v->x;
    d->y = scale * v->y;
    d->z = scale * v->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Completes the axes of the actor from its forward and up vectors. */
static __inline__ void SetAxes(Actor *actor, Vec3 *forward, Vec3 *up)
{
    func_0EB9C8(&actor->right, &actor->up, forward, up, &actor->right);
    Copy(&actor->forward, forward);
}

static __inline__ void Translate(float *out, const float *in, const Vec3 *offset)
{
    func_0EC9F8(out, 0, in, offset->x, offset->y, offset->z);
}

static __inline__ void ScaleAll(float *basis, float scale)
{
    func_0ECE10(0, basis, scale, scale, scale);
}

void func_10FBB0(Actor *actor)
{
    Vec3 *axes;
    Config *config;
    Vec3 direction;
    float scale;

    axes = D_002F3D98;
    config = actor->config;
    Sub3(&direction, &actor->aim, &actor->position);
    NormalizeTo(&actor->targetForward, &direction);
    func_0E5BB8(&actor->forward, &actor->smoothing, &actor->targetForward, (0.1666666716337204f * STEP), 0.8464816808700562f);
    SetAxes(actor, &actor->forward, &axes[1]);
    actor->speed = Min(actor->speed + config->acceleration, config->maxSpeed);
    AddScaled(&actor->position, &actor->position, &actor->forward, actor->speed);
    actor->length = actor->speed * config->stretch * 0.5f;
    func_0EC3A0(actor->world, actor->parent, &actor->right.x);
    ScaleAll(actor->world, actor->scale);
    scale = D_002EFE48;
    Translate(actor->tip, actor->world, &D_001700A8);
    ScaleAll(actor->tip, scale);
    actor->time -= 1.0f;
    if (!(actor->flags & 2) || actor->time < 0.0f) {
        actor->word_238 = 0;
        actor->done = 1;
    }
}
