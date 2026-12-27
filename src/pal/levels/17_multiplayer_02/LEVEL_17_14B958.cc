/* RAC5 role
 * Symbol: func_14B958
 * Name: UpdateFlamethrowerLate
 * Kind: descriptive
 * Subsystem: Weapons / Flamethrower
 * Confidence: high
 * Behavior: Late update of the flamethrower, run once per frame after the
 *   normal update. While the weapon fires it builds the muzzle matrix with a
 *   little random shake, runs the flame particles and the flame hits, keeps
 *   the reached flame length, draws three glow billboards at the muzzle and
 *   from time to time a smoke puff along the flame, and sets the music volume
 *   back to normal in one game mode. After the trigger is released it keeps
 *   the leftover flame particles hanging above the muzzle on a damped spring
 *   for up to 250 frames and frees each particle once it has faded. A set mark
 *   at the end creates one more object in the aim direction with the collected
 *   heat.
 * Evidence: LEVEL_16_153418 traces the flame hits and returns the length,
 *   LEVEL_16_1514D0 and LEVEL_16_1516E0 are other parts of the same weapon
 *   state, func_0D3560 draws the billboards, func_0D6D70 and func_0D6E88
 *   create and update the hanging particles. func_0221E8 with weapon 10
 *   chooses the stronger look. The meaning of the final object (func_16B790)
 *   and of the heat value is inferred from its arguments only.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x14CC50
 */

/* LEVEL_17.REL:0x14CC50 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
};

struct ParticleBody {
    char pad_00[0x10];
    Matrix *source;
    char pad_14[0xC];
    float fade_step;
    char pad_24[4];
    float fade;
    float fade_end;
};

struct Particle {
    char pad_00[0x30];
    ParticleBody body;
};

struct Player {
    char pad_00[0xF8];
    int gadget;
};

struct State {
    Player *player;
    unsigned int count;
    int release;
    float speed;
    float heat;
    unsigned char started;
    unsigned char updated;
    unsigned char upgraded;
    char pad_17;
    Particle *particles[0x80];
    Vec3 points[8];
    float length;
};

struct Weapon {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_40[6];
    unsigned char firing;
    char pad_47[0x11];
    State *state;
};

struct FlameSettings {
    float radius;
    float height;
};

struct Music {
    char pad_00[0xD];
    unsigned char volume;
};

extern "C" {
extern Particle *D_001979C8;
extern const float D_001B10F0;
extern const float D_001B10F4;
extern const float D_001B10F8;
extern const float D_001B10FC;
extern const float D_001B1100;
extern const int D_001B1104;
extern const int D_001B1108;
extern const int D_001B110C;
extern const float D_001B1110;
extern unsigned int D_001B112C;
extern const Vec4 D_001C01B8;
extern const Vec4 D_001C01C8;
extern const Vec4 D_001C01E8;
extern const Vec4 D_001C01F8;
extern int D_001C3920;
extern const unsigned int D_001C6958[];
extern const unsigned int D_001C6970;
extern const unsigned int D_001C6988;
extern const FlameSettings D_001C6990;
extern const unsigned int D_001C69B4;
extern Music D_001D0F30;

extern int rand(void);
extern float sqrtf(float x);
extern int func_021FE0(int gadget, int upgrade, int bank);
extern int func_0221E8(int gadget, int bank);
extern Matrix *func_036DA0(Player *player);
extern float func_070668(Weapon *weapon, Matrix *matrix, int joint);
extern void func_070748(Weapon *weapon, Vec4 *position, int joint);
extern void func_088DF0(Particle *particle);
extern void func_0D3560(int blend, const Vec4 *start, const Vec4 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin, unsigned int color, float alpha, int mode, int texture, float rate, int unread, int alternate, int kind, unsigned int tint);
extern int func_0D6D70(Particle **particles, const FlameSettings *settings, Matrix *source, int kind, int held);
extern void func_0D6E88(Particle *particle);
extern void func_0E9700(Vec3 *position, Vec4 *direction, const unsigned int *color);
extern void func_14B288(Weapon *weapon, Matrix *matrix, int strong);
extern float func_14C4F0(Weapon *weapon, Matrix *matrix, int strong);
extern void *func_16B790(float scale, float life, Weapon *weapon, Vec4 *position, Vec4 *direction, int texture);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline float Random(float low, float high)
{
    float range = high - low;

    return low + range * Random01();
}

static inline void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Negate(Vec4 *out, const Vec4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, float scale)
{
    out->x += a->x * scale;
    out->y += a->y * scale;
    out->z += a->z * scale;
}

static inline void Move(Vec3 *out, const Vec4 *from, float scale, const Vec4 *way)
{
    out->x = scale * way->x + from->x;
    out->y = scale * way->y + from->y;
    out->z = scale * way->z + from->z;
}

static inline void Subtract(Vec4 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Pulls the flame anchor towards its target as a damped spring. */
static inline void Follow(Vec3 *point, float *speed, const Vec3 *target)
{
    float rate = 0.05f;
    float decay = 0.95122945f;
    float target_x = target->x;
    float target_y = target->y;
    float target_z = target->z;
    float x = point->x - target_x;
    float y = point->y - target_y;
    float z = point->z - target_z;
    float distance = Sqrt(x * x + y * y + z * z);
    float step = (*speed + distance * rate) * decay;
    float left = step + distance * decay;

    *speed = step - left * rate;
    if (left <= 0.0f) {
        *speed = 0.0f;
        point->x = target_x;
        point->y = target_y;
        point->z = target_z;
    } else {
        float scale = left / distance;

        point->x = target_x + x * scale;
        point->y = target_y + y * scale;
        point->z = target_z + z * scale;
    }
}

/* One glow billboard at the muzzle; the end offset is the shared zero vector. */
static inline void SpawnGlow(const Matrix *matrix, float size, unsigned int color, int texture, float frames, int blend, int mode, float turn)
{
    func_0D3560(blend, &matrix->position, &D_001C01B8, size, 0.0f, frames, 1.0f, turn, -(0.10000001f * STEP), color, 1.0f, mode, texture, 0.0f, 0, 1, 0, 0xFFFFFFFF);
}

/* The same glow with the usual frame count. */
static inline void SpawnSteadyGlow(const Matrix *matrix, float size, unsigned int color, int texture, int blend, int mode, float turn)
{
    SpawnGlow(matrix, size, color, texture, D_001B1110, blend, mode, turn);
}

static inline bool IsFaded(const ParticleBody *body)
{
    return body->fade > body->fade_end && body->fade + body->fade_step <= 0.0f;
}

/* Frees one flame particle; the last one is only marked as gone. */
static inline void Destroy(Particle *particle)
{
    if (particle) {
        if (particle == D_001979C8)
            D_001979C8 = 0;
        else
            func_088DF0(particle);
    }
}

/* Drops a particle and moves the last one into its slot. */
#define REMOVE_PARTICLE(state, index, particle) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        Destroy(particle); \
        (state)->count--; \
        if ((state)->count) { \
            (state)->particles[index] = (state)->particles[(state)->count]; \
            (index)--; \
        } \
    } while (0)

static inline void RestoreMusic(void)
{
    if (D_001C3920 == 9 && (unsigned int)(D_001D0F30.volume - 1) < 0x3F)
        D_001D0F30.volume = 0x80;
}

extern "C" void func_14B958(Weapon *weapon)
{
    State *state = weapon->state;
    Player *player = state->player;

    if (!state->updated)
        return;
    state->updated = 0;
    if (weapon->firing == 1) {
        Matrix matrix;
        Vec3 forward;

        func_070668(weapon, &matrix, 6);
        Copy(&forward, &matrix.forward);
        Negate(&matrix.forward, &matrix.up);
        Copy(&matrix.up, &matrix.right);
        Copy(&matrix.right, &forward);

        int strong = func_0221E8(10, player->gadget);

        matrix.position.x += Random(-0.03f, 0.03f);
        matrix.position.y += Random(-0.03f, 0.03f);
        matrix.position.z += Random(-0.03f, 0.03f);
        if (strong)
            AddScaled(&matrix.position, &weapon->up, -0.35f);
        else
            AddScaled(&matrix.position, &weapon->up, -0.4f);
        func_14B288(weapon, &matrix, strong);

        float length = func_14C4F0(weapon, &matrix, strong);

        if (length > 0.0f)
            state->length = length;
        else
            state->length = strong ? 12.0f : 6.0f;
        SpawnGlow(&matrix, D_001B10F0, D_001C6958[2], D_001B1104, D_001B1110, 1, 3, 0.36f);

        float outer_size;
        float inner_size;
        unsigned int color;

        if (strong) {
            inner_size = D_001B1100;
            outer_size = D_001B10F8;
            color = D_001C6970;
        } else {
            inner_size = D_001B10FC;
            outer_size = D_001B10F4;
            color = D_001C6958[0];
        }
        SpawnSteadyGlow(&matrix, outer_size, D_001C6958[1], D_001B1108, 0, 1, -(0.20000002f * STEP));
        SpawnGlow(&matrix, inner_size, color, D_001B110C, D_001B1110, 0, 1, -(0.10000001f * STEP));
        if (func_021FE0(10, 25, state->player->gadget))
            state->length += state->heat * 0.1f;
        if (D_001B112C == 0) {
            Vec3 smoke;

            Move(&smoke, &matrix.position, Random(0.3f, state->length), &matrix.forward);
            func_0E9700(&smoke, &matrix.forward, &D_001C6988);
        }
        D_001B112C = (D_001B112C + 1) % 7;
        RestoreMusic();
    } else if (state->release != 0) {
        Matrix matrix;
        Vec3 *point = &state->points[0];

        func_070748(weapon, &matrix.position, 6);
        matrix.position.w = 1.0f;
        if (func_0221E8(10, player->gadget))
            AddScaled(&matrix.position, &weapon->up, -0.3f);
        else
            AddScaled(&matrix.position, &weapon->up, -0.2f);
        if (state->release == 250) {
            Copy4(&matrix.forward, &D_001C01E8);
            Copy4(&matrix.up, &D_001C01C8);
            Copy4(&matrix.right, &D_001C01F8);
            state->count = func_0D6D70(state->particles, &D_001C6990, &matrix, 1, 1);
            Copy(point, &matrix.position);
            point->y += D_001C6990.height;
        } else {
            Vec3 target;

            Copy(&target, &matrix.position);
            target.y += D_001C6990.height;
            Follow(point, &state->speed, &target);
            Subtract(&matrix.up, point, &matrix.position);
            Normalize(&matrix.up);
            Cross(&matrix.right, &matrix.up, &D_001C01E8);
            Normalize(&matrix.right);
            Cross(&matrix.forward, &matrix.right, &matrix.up);
        }
        for (unsigned int i = 0; i < state->count; i++) {
            Particle *particle = state->particles[i];
            ParticleBody *body = &particle->body;

            body->source = &matrix;
            if ((unsigned int)state->release <= D_001C69B4 && IsFaded(body)) {
                REMOVE_PARTICLE(state, i, particle);
            } else {
                func_0D6E88(particle);
            }
        }
        state->release--;
    }
    if (state->upgraded) {
        Vec4 direction = func_036DA0(state->player)->forward;
        Vec4 position;

        func_070748(weapon, &position, 6);
        AddScaled(&position, &weapon->up, -0.35f);
        func_16B790(0.6f, state->heat, weapon, &position, &direction, 0x51);
        state->upgraded = 0;
        state->heat = 0.0f;
    }
}
