/* RAC5 role
 * Symbol: func_0610D8
 * Name: StartSkidMode
 * Kind: inferred
 * Subsystem: Player / Movement modes
 * Confidence: low
 * Behavior: Starts mode 5 of the player state machine at D_00242378. Takes
 *   the flat direction from the player to the camera, turns it by a random
 *   angle of 5 to 15 degrees to a random side and gives it a length of 0.025.
 *   Resets the first two smoothing records, copies direction and position into
 *   the mode record, rebuilds the three axes of the player from the up vector
 *   and the direction, starts animation 0x32 with speed 0.5 and calls
 *   func_0EF270 with the player position.
 * Evidence: func_060610 is called with the current mode byte and 5.
 *   func_000F68 returns the active camera object, with D_00220D40 as fallback,
 *   func_122470 rotates a vector around an axis by an angle, func_013428
 *   initializes a smoothing record and func_07D358 starts an animation. That
 *   the mode is a skid or knock-back is only a guess from the random
 *   direction.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x061258
 */

/* LEVEL_10.REL:0x061258 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    float value;
    float target;
    int active;
    float rate;
    float damping;
    float limit;
} Smoother;

typedef struct {
    char pad_00[8];
    float speed;
} Motion;

typedef struct {
    char pad_00[0x48];
    Motion *motion;
} Actor;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Camera;

typedef struct {
    char pad_000[0x20];
    Vec4 position;
    Vec4 last_position;
    Vec4 velocity;
    Smoother smoothers[9];
    char pad_128[0xC];
    float field_134;
    char pad_138[0x24];
    float field_15C;
    float field_160;
    char pad_164[0x52];
    unsigned char field_1B6;
} ModeState;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_040[0xC8];
    unsigned char mode;
    char pad_109[0xAB];
    Vec3 velocity;
    char pad_1C0[0x1AC];
    int animation;
    char pad_370[0x22C];
    Actor *actor;
} Player;

extern ModeState D_00242378;
extern Camera D_00220D40;
extern Vec3 D_00220E08;

extern int rand(void);
extern float sqrtf(float x);
extern Camera *func_000F68(void);
extern void func_060610(Player *player, unsigned char from, unsigned char to);
extern void func_03A4E8(Player *player);
extern void func_122470(Vec3 *out, Vec3 *in, float angle, Vec3 *axis);
extern void func_013428(Smoother *smoother, float value, float rate, float damping, float limit);
extern void func_07D358(Actor *actor, unsigned int animation, float blend, int mode, int enabled, float time);
extern void func_0EF270(unsigned int index, Vec3 *position);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline int RandomBelow(int count)
{
    return rand() % count;
}

static inline float RandomSign(void)
{
    return RandomBelow(2) * 2.0f + -1.0f;
}

/* Random value between low and high, on a random side of zero. */
static inline float RandomBothSides(float low, float high)
{
    float size = high - low;
    float offset = Random01() * size;
    float sign = RandomSign();

    return (low + offset) * sign;
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = Dot(v, v);

    if (!(square < 2.3841858e-7f)) {
        float k = 1.0f / Sqrt(square);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = Dot(v, v);

    if (!(square < 2.3841858e-7f)) {
        float k = length / Sqrt(square);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

void func_0610D8(Player *player)
{
    Camera *camera;

    func_060610(player, player->mode, 5);
    D_00242378.field_1B6 = 1;
    D_00242378.field_134 = (3.0f / 50.0f);
    func_03A4E8(player);
    camera = func_000F68() ? func_000F68() : &D_00220D40;
    Sub(&player->velocity, &camera->position, (Vec3 *)&player->position);
    player->velocity.y = 0.0f;
    func_122470(&player->velocity, &player->velocity, RandomBothSides(0.08726647f, 0.2617994f), &D_00220E08);
    func_013428(&D_00242378.smoothers[0], 0.0f, 0.15f, 0.2f, 100000.0f);
    func_013428(&D_00242378.smoothers[1], 0.0f, 0.15f, 0.2f, 100000.0f);
    player->velocity.y = 0.0f;
    SetLength(&player->velocity, (3.0f / 100.0f));
    Copy((Vec3 *)&D_00242378.velocity, &player->velocity);
    D_00242378.field_160 = (160.00319f / STEP);
    D_00242378.field_15C = (160.00319f / STEP);
    Copy((Vec3 *)&D_00242378.position, (Vec3 *)&player->position);
    D_00242378.smoothers[0].value = 0.0f;
    Copy((Vec3 *)&player->up, &D_00220E08);
    Cross((Vec3 *)&player->right, (Vec3 *)&player->up, &player->velocity);
    Normalize((Vec3 *)&player->right);
    Cross((Vec3 *)&player->forward, (Vec3 *)&player->right, (Vec3 *)&player->up);
    Copy((Vec3 *)&D_00242378.last_position, (Vec3 *)&player->position);
    player->animation = 0x32;
    func_07D358(player->actor, 0x32, 0.1f, 0, 1, 0.0f);
    player->actor->motion->speed = 0.5f;
    func_0EF270(0, (Vec3 *)&player->position);
}
