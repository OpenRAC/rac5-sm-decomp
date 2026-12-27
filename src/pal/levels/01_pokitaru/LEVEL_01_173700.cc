/* RAC5 role
 * Symbol: func_173700
 * Name: UpdateFlamethrowerLate
 * Kind: inferred
 * Subsystem: Weapons / Flamethrower
 * Confidence: high
 * Behavior: Late update of the flamethrower. While the weapon fires it
 *   builds a matrix at the muzzle with a small random offset, lets func_173030
 *   bend the flame and func_174298 deal the damage, stores the resulting
 *   length and draws three glow layers, with a smoke cone on every seventh
 *   call. After the trigger is released it creates the particles of the
 *   remaining flame once and lets them follow the muzzle with a damped spring
 *   until they have faded. When the upgrade flag is set it starts one larger
 *   flame with func_1B0720 and clears the stored heat.
 * Evidence: LEVEL_01 0x172350 installs func_173700 as the update hook of the
 *   flamethrower. Gadget number 10 is used in both upgrade queries, and
 *   func_174298 gets the muzzle matrix built here. The counter at offset 8 of
 *   the state is tested against 250 when the leftover flame is created. The test of
 *   D_0021A7F0 against 9 and the change to D_00230F30 belong to a skill
 *   tracker used by other functions, their purpose here is not established.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x174A58
 */

/* LEVEL_01.REL:0x174A58 */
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
extern Particle *D_001F6398;
extern float D_00207900;
extern float D_00207904;
extern float D_00207908;
extern float D_0020790C;
extern float D_00207910;
extern int D_00207914;
extern int D_00207918;
extern int D_0020791C;
extern float D_00207920;
extern unsigned int D_0020793C;
extern Vec4 D_00217E78;
extern Vec4 D_00217E88;
extern Vec4 D_00217E98;
extern Vec4 D_00217EA8;
extern int D_0021A7F0;
extern unsigned int D_002212D8[];
extern unsigned int D_002212F0;
extern unsigned int D_00221308;
extern const FlameSettings D_00221310;
extern const unsigned int D_00221334;
extern Music D_00230F30;

extern int rand(void);
extern float sqrtf(float x);
extern int func_024C98(int gadget, int upgrade, int bank);
extern int func_024EA0(int gadget, int bank);
extern Matrix *func_03B410(Player *player);
extern float func_07CFB8(Weapon *weapon, Matrix *matrix, int joint);
extern void func_07D098(Weapon *weapon, Vec4 *position, int joint);
extern void func_097840(Particle *particle);
extern void func_0E4C48(int blend, const Vec4 *start, const Vec4 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin, unsigned int color, float alpha, int mode, int texture, float rate, int unread, int alternate, int kind, unsigned int tint);
extern unsigned int func_0E9620(Particle **particles, const FlameSettings *settings, Matrix *source, int kind, int held);
extern void func_0E9738(Particle *particle);
extern void func_104598(Vec3 *position, Vec4 *direction, unsigned int *color);
extern void func_173030(Weapon *weapon, Matrix *matrix, int strong);
extern float func_174298(Weapon *weapon, Matrix *matrix, int strong);
extern void *func_1B0720(float scale, float life, Weapon *weapon, Vec4 *position, Vec4 *direction, int texture);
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

static inline Vec4 *Position(Matrix *matrix)
{
    return &matrix->position;
}

static inline void Glow(int blend, const Vec4 *position, float size, float life, float turn, unsigned int color, int mode, int texture)
{
    func_0E4C48(blend, position, &D_00217E78, size, 0.0f, life, 1.0f, turn, -(0.10000001f * STEP), color, 1.0f, mode, texture, 0.0f, 0, 1, 0, 0xFFFFFFFF);
}

static inline bool IsFaded(const ParticleBody *body)
{
    return body->fade > body->fade_end && body->fade + body->fade_step <= 0.0f;
}

/* Frees one flame particle and clears the pointer; the particle that is being updated is only marked as gone. */
#define DESTROY(particle) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        if ((particle) != 0) { \
            if ((particle) == D_001F6398) \
                D_001F6398 = 0; \
            else \
                func_097840(particle); \
        } \
        (particle) = 0; \
    } while (0)

static inline void RestoreMusic(void)
{
    if (D_0021A7F0 == 9 && (unsigned int)(D_00230F30.volume - 1) < 0x3F)
        D_00230F30.volume = 0x80;
}

extern "C" void func_173700(Weapon *weapon)
{
    State *state = weapon->state;
    Player *player = state->player;

    if (!state->updated)
        return;
    state->updated = 0;
    if (weapon->firing == 1) {
        Matrix matrix;
        Vec3 forward;
        float length;
        float outer_size;
        float inner_size;
        unsigned int color;

        func_07CFB8(weapon, &matrix, 6);
        Copy(&forward, &matrix.forward);
        Negate(&matrix.forward, &matrix.up);
        Copy(&matrix.up, &matrix.right);
        Copy(&matrix.right, &forward);

        int strong = func_024EA0(10, player->gadget);

        matrix.position.x += Random(-0.03f, 0.03f);
        matrix.position.y += Random(-0.03f, 0.03f);
        matrix.position.z += Random(-0.03f, 0.03f);
        if (strong)
            AddScaled(&matrix.position, &weapon->up, -0.35f);
        else
            AddScaled(&matrix.position, &weapon->up, -0.4f);
        func_173030(weapon, &matrix, strong);
        length = func_174298(weapon, &matrix, strong);
        if (length > 0.0f)
            state->length = length;
        else
            state->length = strong ? 12.0f : 3.0f;
        Glow(1, Position(&matrix), D_00207900, D_00207920, 0.36f, D_002212D8[2], 3, D_00207914);
        if (strong) {
            inner_size = D_00207910;
            outer_size = D_00207908;
            color = D_002212F0;
        } else {
            inner_size = D_0020790C;
            outer_size = D_00207904;
            color = D_002212D8[0];
        }
        Glow(0, Position(&matrix), outer_size, D_00207920, -(0.20000002f * STEP), D_002212D8[1], 1, D_00207918);
        Glow(0, Position(&matrix), inner_size, D_00207920, -(0.10000001f * STEP), color, 1, D_0020791C);
        if (func_024C98(10, 25, state->player->gadget))
            state->length += state->heat * 0.1f;
        if (D_0020793C == 0) {
            Vec3 smoke;

            Move(&smoke, &matrix.position, Random(0.3f, state->length), &matrix.forward);
            func_104598(&smoke, &matrix.forward, &D_00221308);
        }
        D_0020793C = (D_0020793C + 1) % 7;
        RestoreMusic();
    } else if (state->release != 0) {
        Matrix matrix;
        Vec3 *point = &state->points[0];

        func_07D098(weapon, &matrix.position, 6);
        matrix.position.w = 1.0f;
        if (func_024EA0(10, player->gadget))
            AddScaled(&matrix.position, &weapon->up, -0.3f);
        else
            AddScaled(&matrix.position, &weapon->up, -0.2f);
        if (state->release == 250) {
            Copy4(&matrix.forward, &D_00217E98);
            Copy4(&matrix.up, &D_00217E88);
            Copy4(&matrix.right, &D_00217EA8);
            state->count = func_0E9620(state->particles, &D_00221310, &matrix, 1, 1);
            Copy(point, &matrix.position);
            point->y += D_00221310.height;
        } else {
            Vec3 target;

            Copy(&target, &matrix.position);
            target.y += D_00221310.height;
            Follow(point, &state->speed, &target);
            Subtract(&matrix.up, point, &matrix.position);
            Normalize(&matrix.up);
            Cross(&matrix.right, &matrix.up, &D_00217E98);
            Normalize(&matrix.right);
            Cross(&matrix.forward, &matrix.right, &matrix.up);
        }
        for (unsigned int i = 0; i < state->count; i++) {
            Particle *particle = state->particles[i];
            ParticleBody *body = &particle->body;

            body->source = &matrix;
            if ((unsigned int)state->release <= D_00221334 && IsFaded(body)) {
                DESTROY(particle);
                state->count--;
                if (state->count) {
                    state->particles[i] = state->particles[state->count];
                    i--;
                }
            } else {
                func_0E9738(particle);
            }
        }
        state->release--;
    }
    if (state->upgraded) {
        Vec4 direction = func_03B410(state->player)->forward;
        Vec4 position;

        func_07D098(weapon, &position, 6);
        AddScaled(&position, &weapon->up, -0.35f);
        func_1B0720(0.4f, state->heat, weapon, &position, &direction, 0x51);
        state->upgraded = 0;
        state->heat = 0.0f;
    }
}
