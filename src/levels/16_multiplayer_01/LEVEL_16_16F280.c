/* RAC5 role
 * Symbol: func_16F280
 * Name: RobotHeadMP_update
 * Kind: descriptive
 * Subsystem: Enemies / Robot head
 * Confidence: high
 * Behavior: Runs one frame of the multiplayer robot head. Depending on its
 *   state it remembers its post, waits for a player in range, turns toward and
 *   chases the target, bites it once per attack with the damage of the current
 *   level, falls after death, or flies back to its post and faces the stored
 *   direction again. State changes go through func_16FB28.
 * Evidence: The class callback table names this function
 *   RobotHeadMP::update. func_170290 finds a player in the trigger volume,
 *   func_1703A0 picks the next chase state, func_013D40 tests the bite cone,
 *   the hit callback of the target receives a value of D_001CECD0 indexed by
 *   the level, and func_186AB8 moves the falling body. The state names are
 *   inferred from these calls.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16F280; one complete USA placement
 */

/* LEVEL_16.REL:0x16F280 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char bytes[4];
} Bytes;

struct Moby;

typedef struct {
    char pad00[0x28];
    void (*step)(struct Moby *moby);
} Hooks;

typedef struct {
    char pad00[0x10];
    Hooks *hooks;
    char pad14[0x0C];
    int (*onHit)(struct Moby *moby, int kind, int count, Vec4 *position, Vec4 *direction, struct Moby *owner, float damage);
} Model;

typedef struct {
    float x;
    float z;
    float turnX;
    float turnZ;
    char pad10[0x20];
    void *spawner;
    float range;
} Config;

typedef struct {
    float x;
    float z;
    float frontX;
    float frontZ;
} Post;

typedef struct {
    char pad00[0x24];
    Post post;
    char pad34[0x0C];
    char body[0x1C];
    struct Moby *target;
    char pad60[4];
    float age;
    unsigned char slot;
    char pad69;
    unsigned char homeState;
    unsigned char bitten;
} Runtime;

typedef struct Moby {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
    Model *model;
    char pad44;
    unsigned char state;
    unsigned char ready;
    char pad47[0x0D];
    Config *config;
    Runtime *runtime;
    char pad5C[0x14];
    float timer;
} Moby;

typedef struct {
    char pad00[0x10];
    float damage;
    char pad14[0x0C];
} Tuning;

extern float D_001C2820;
extern Tuning D_001CECD0[];
extern int D_001D04A0;
extern float D_001D769C[];
extern char D_001D76C0[];
extern Bytes D_001D7720;

extern void *memset(void *out, int value, unsigned int size);
extern float sqrtf(float x);
extern float func_013150(Moby *moby, float *turnX, float *turnZ, Vec4 *target, float *spring);
extern void func_013260(Moby *moby, float *turnX, float *turnZ, Vec4 *direction, float *spring);
extern int func_013D40(Moby *moby, Moby *target, float height, float distance, float cone);
extern int func_02DF88(float speed, Config *config, Moby *moby, char *tuning, unsigned int flags);
extern int func_02EA00(Config *config, Moby *moby, char *tuning, Moby *target, Bytes animations, unsigned int flags);
extern int func_02EBD0(float facing, Config *config, Moby *moby, char *tuning, int animation);
extern float func_06FB28(Moby *moby);
extern int func_06FB50(Moby *moby, int flag);
extern void func_06FBD0(Moby *moby, float blend, unsigned int animation);
extern int func_06FDC0(Moby *moby);
extern void func_14AD70(void *spawner, int slot);
extern void func_16FB28(Moby *moby, int state);
extern void func_16FD70(Moby *moby);
extern void func_16FD90(Moby *moby);
extern int func_170290(Moby *moby);
extern int func_1703A0(Moby *moby);
extern int func_186AB8(char *body, Moby *moby, float lift);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ void SetPost(Post *post, float x, float z, float frontX, float frontZ)
{
    post->x = x;
    post->z = z;
    post->frontX = frontX;
    post->frontZ = frontZ;
}

static __inline__ void SetFlat(Vec4 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static __inline__ void SetGoal(Config *config, float x, float z)
{
    config->x = x;
    config->z = z;
}

static __inline__ void Step(Moby *moby)
{
    if (moby->model->hooks->step)
        moby->model->hooks->step(moby);
}

void func_16F280(Moby *moby, float dt)
{
    Runtime *runtime = moby->runtime;
    Config *config = moby->config;

    runtime->age += 0.033333335f;
    switch (moby->state) {
    case 0:
        SetPost(&runtime->post, moby->position.x, moby->position.z, moby->front.x, moby->front.z);
        runtime->homeState = 1;
        func_16FB28(moby, 1);
        break;
    case 1:
        if (func_170290(moby))
            func_16FB28(moby, 2);
        break;
    case 2:
        func_013150(moby, &config->turnX, &config->turnZ, &runtime->target->position, D_001D769C);
        if (func_06FB50(moby, 0))
            func_16FD70(moby);
        break;
    case 3:
        if (func_1703A0(moby) == 3) {
            Bytes animations = D_001D7720;

            if (func_02EA00(config, moby, D_001D76C0, runtime->target, animations, 0))
                func_16FB28(moby, 4);
            Step(moby);
        }
        break;
    case 4:
        if (func_1703A0(moby) == 3) {
            if (func_02EBD0(0.1f, config, moby, D_001D76C0, 0))
                func_16FB28(moby, 3);
            Step(moby);
        }
        break;
    case 5: {
        float progress = func_06FB28(moby);

        if (progress >= 0.53333336f && progress <= 0.6666667f) {
            func_16FD90(moby);
            if (runtime->target && !runtime->bitten) {
                if (func_013D40(moby, runtime->target, 0.75f, 4.0f, 0.1f)) {
                    runtime->target->model->onHit(runtime->target, 2, 1, &moby->position, &moby->front, moby, D_001CECD0[D_001D04A0 - 16].damage);
                    runtime->bitten = 1;
                }
            }
            if (moby->ready)
                moby->ready = 0;
        }
        if (func_06FB50(moby, 0))
            func_16FB28(moby, 6);
        break;
    }
    case 6:
        moby->timer -= dt;
        if (moby->timer <= 0.0f) {
            if (runtime->target) {
                Vec3 direction;
                float distance;

                Subtract(&direction, &runtime->target->position, &moby->position);
                distance = Normalize(&direction);
                if (Dot(&direction, &moby->front) < 0.1f || distance > 2.0f)
                    func_16FB28(moby, 3);
                else
                    func_16FB28(moby, 5);
            }
        }
        break;
    case 7:
        if (func_06FB50(moby, 0) && func_06FDC0(moby) == 4)
            func_06FBD0(moby, 0.0f, 5);
        if (func_186AB8(runtime->body, moby, 0.5f))
            func_16FB28(moby, 8);
        break;
    case 10:
        moby->timer -= dt;
        if (moby->timer <= 0.0f) {
            config->range *= 0.6666667f;
            func_16FB28(moby, 11);
        }
        break;
    case 11:
        SetGoal(config, runtime->post.x, runtime->post.z);
        if (!func_02DF88(D_001C2820, config, moby, D_001D76C0, 0)) {
            Vec4 direction = { 0.0f, 0.0f, 0.0f, 1.0f };

            SetFlat(&direction, runtime->post.frontX, runtime->post.frontZ);
            func_013260(moby, &config->turnX, &config->turnZ, &direction, D_001D769C);
            if (direction.x * moby->front.x + direction.z * moby->front.z >= 0.9990000128746033f) {
                func_14AD70(config->spawner, runtime->slot);
                func_16FB28(moby, runtime->homeState);
                break;
            }
        }
        Step(moby);
        break;
    case 12:
        if (func_06FB50(moby, 0))
            func_1703A0(moby);
        break;
    }
}
