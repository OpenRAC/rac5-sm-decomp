/* RAC5 role
 * Symbol: func_1553D0
 * Name: ArmorPickup_Update
 * Kind: descriptive
 * Subsystem: Pickups / ArmorPickup
 * Confidence: high
 * Behavior: Runs one frame of the armor pickup. While its base object is in
 *   state 0 the pickup stays hidden. In the waiting state it turns by 3
 *   degrees, follows the movement of its base, and starts the pick-up scene
 *   when the player is within 1.5 units: it replaces the update hook of the
 *   player, faces the pickup along a stored direction, and starts the camera
 *   and the player animation. In the second state it waits for that animation
 *   and then completes the pickup. A visible pickup is queued for its glow
 *   effect.
 * Evidence: The module names this callback ArmorPickup::update; D_002843D0
 *   is the player, whose hook is saved and replaced by func_155A98,
 *   func_084A40 tests the end of animation 0x51, func_155948 completes the
 *   pickup, and func_155380 is the queued draw callback. The meaning of the
 *   special flag and of pickup kind 8 is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1566B8
 */

/* LEVEL_08.REL:0x1566B8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[12];
} Rotation;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Pickup Pickup;

typedef struct {
    float height;
    float distance;
    float lift;
    float pitch;
    float yaw;
    Pickup *base;
    char pad18[8];
    unsigned char special;
} PickupConfig;

typedef struct {
    char pad00[0x30];
    Matrix matrix;
    float basePosition[3];
    char pad7C[8];
    void (*update)(void *moby);
} PickupState;

struct Pickup {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    unsigned char kind;
    char pad47[0x0D];
    PickupConfig *config;
    PickupState *data;
    char pad5C[8];
    int flags;
};

typedef struct {
    char pad00[0xDC];
    void (*update)(void *moby);
} Hooks;

typedef struct {
    char pad00[0x48];
    Hooks *hooks;
} PlayerMoby;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0xC4];
    short mode;
    short nextMode;
    char pad104[0x498];
    PlayerMoby *moby;
} Player;

extern char D_00001370[];
extern Vec4 D_0024F7E0;
extern Pickup *D_0025039C;
extern Vec4 D_00261B08;
extern Vec4 D_00266300;
extern Player D_002843D0;
extern char D_003E0C28[];

extern float sqrtf(float x);
extern void func_0010F0(int index, char *update, char *camera);
extern void func_00D730(char *camera, Vec4 *target, float yaw, float pitch, float height, float distance, float lift);
extern int func_014850(float *value, int a, int b, float f);
extern void func_024460(Player *player, int mode);
extern int func_03DB08(Player *player);
extern void func_040EE0(int value);
extern void func_051010(Player *player, Matrix *matrix);
extern void func_059EA8(Player *player);
extern int func_084A40(PlayerMoby *moby, int mode);
extern void func_084AC8(PlayerMoby *moby, float time, unsigned int animation);
extern void func_084C98(PlayerMoby *moby, unsigned int animation, float blend, int a, int b, float rate);
extern void func_0854C0(float value);
extern void func_0A1578(void (*callback)(void *context, Pickup *pickup), Pickup *pickup, int a, int b);
extern void func_115A00(PickupState *state, Vec4 *step, int count);
extern void func_135350(Rotation *out, float angle);
extern void func_136250(Matrix *out, Matrix *a, Rotation *b);
extern void func_137108(Vec3 *out, Matrix *matrix, Vec4 *in);
extern void func_155380(void *context, Pickup *pickup);
extern void func_155948(Pickup *pickup);
extern void func_155A98(void *moby);

static __inline__ void Subtract(Vec3 *out, Vec4 *a, float *b)
{
    out->x = a->x - b[0];
    out->y = a->y - b[1];
    out->z = a->z - b[2];
}

static __inline__ void Add(Vec4 *v, Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Store3(float *out, Vec4 *in)
{
    out[0] = in->x;
    out[1] = in->y;
    out[2] = in->z;
}

static __inline__ void Copy4(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Follow(Vec4 *position, Vec4 *base, float *previous)
{
    Vec3 delta;

    Subtract(&delta, base, previous);
    Add(position, &delta);
    Store3(previous, base);
}

static __inline__ void Set3(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(Vec4 *v, Vec4 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

static __inline__ float DistanceSquared(Vec4 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void Cross(Vec4 *o, Vec4 *a, Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void CompleteBasis(Matrix *m, Vec4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

void func_1553D0(Pickup *pickup)
{
    PickupConfig *config = pickup->config;
    PickupState *data = pickup->data;
    Player *player = &D_002843D0;
    if (config->base) {
        if (config->base->state == 0) {
            pickup->flags |= 0x20;
            return;
        }
        pickup->flags &= ~0x20;
    }
    switch (pickup->state) {
    case 0: {
        Rotation rotation;

        func_135350(&rotation, (0.052359883f * STEP));
        func_136250(&pickup->matrix, &pickup->matrix, &rotation);
        if (config->base)
            Follow(&pickup->matrix.position, &config->base->matrix.position, data->basePosition);
        if (DistanceSquared(&pickup->matrix.position, &player->position) <= 2.25f) {
            Vec3 position;

            if ((unsigned char)func_03DB08(&D_002843D0)) {
                func_155948(pickup);
                return;
            }
            pickup->state = 1;
            player->mode = 0x43;
            player->nextMode = 0x43;
            func_024460(player, 0);
            data->update = player->moby->hooks->update;
            player->moby->hooks->update = func_155A98;
            D_0025039C = pickup;
            func_0854C0(0.0f);
            Copy4(&pickup->matrix.forward, &data->matrix.forward);
            CompleteBasis(&pickup->matrix, &D_00261B08);
            func_137108(&position, &data->matrix, &D_00266300);
            Set3(&pickup->matrix.position, position.x, position.y, position.z);
            if (config->special) {
                func_084C98(player->moby, 0x51, 0.125f, 0, 1, 0.0f);
                func_059EA8(player);
            } else {
                func_00D730(D_003E0C28, &pickup->matrix.position, config->yaw, config->pitch, config->height, config->distance, config->lift);
                func_0010F0(0, D_00001370, D_003E0C28);
                func_014850(&data->matrix.position.x, 0, 1, 1.0f);
                if (pickup->kind == 8) {
                    pickup->matrix.position.y = 27.861f;
                    AddScaled(&pickup->matrix.position, &pickup->matrix.forward, -0.2f);
                }
                func_051010(&D_002843D0, &data->matrix);
                func_084AC8(D_002843D0.moby, 0.0f, 0x51);
                func_040EE0(1);
            }
        }
        break;
    }
    case 1:
        if (func_084A40(player->moby, 0)) {
            pickup->flags |= 0x20;
            func_155948(pickup);
        } else if (config->special) {
            func_059EA8(player);
        } else {
            func_040EE0(1);
        }
        break;
    }
    if (!(pickup->flags & 0x20)) {
        func_115A00(data, &D_0024F7E0, 2);
        func_0A1578(func_155380, pickup, 0, 0);
    }
}
