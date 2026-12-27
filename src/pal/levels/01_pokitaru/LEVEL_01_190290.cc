/* RAC5 role
 * Symbol: func_190290
 * Name: UpdateTwinExhaust
 * Kind: inferred
 * Subsystem: Enemies / Exhaust effect
 * Confidence: medium
 * Behavior: Runs when the pending flag of the object is set, and clears it.
 *   In states 8, 9, 11, 12 and 13 it reads a joint of the attached spark
 *   object and updates that object. In states 14 and 15 it handles two joints:
 *   it turns the joint matrix by a quarter, moves it back by 0.05, creates or
 *   updates the attached emitters with it and throws one short line particle
 *   with a random size, length and direction from the joint. In state 15 the
 *   end point of the line also follows the velocity stored in the object. The
 *   first pass marks the emitters as created.
 * Evidence: func_0E88A8 creates the emitters that follow a source matrix and
 *   func_0E8C08 updates one. func_0E4C48 emits one line particle, and
 *   func_125D40 moves a direction into the space of the joint matrix. The
 *   address of this function is stored by code at LEVEL_01 0x18DDF8, which
 *   sets up the object. The class of the object and the names of its states
 *   are not established.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x191708
 */

/* LEVEL_01.REL:0x191708 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec2 {
    float x;
    float y;
};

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
    Vec4 row[4];
};

struct EmitterConfig {
    char pad00[0x2C];
    unsigned int count;
};

struct Emitter {
    char pad00[0x40];
    Matrix *source;
};

struct SparkActor;

struct ActorState {
    char pad00[0x468];
    Emitter *emitters[8];
    Vec2 offset;
    float height;
    char pad494[4];
    float speed;
    char pad49C[8];
    SparkActor *spark;
    char pad4A8[0x4C];
    float effectTime;
    char pad4F8[2];
    unsigned char initialized;
    unsigned char pending;
};

struct Actor {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    ActorState *privateState;
};

extern "C" {
extern const int D_00223E50[2];
extern const EmitterConfig D_00223E58;

extern int rand(void);
extern float sinf(float x);
extern float cosf(float x);
extern int func_02A3F0(unsigned int bit);
extern void func_0744D8(void *actor, void *effectTime);
extern float func_07CFB8(void *actor, void *matrix, int index);
extern void func_18D850(SparkActor *spark, float time);
extern int func_0E88A8(Emitter **out, const EmitterConfig *config, Matrix *source, int count, int flagA, int flagB);
extern void func_0E8C08(Emitter *emitter);
extern void func_125D40(Vec4 *out, const Matrix *matrix, const Vec3 *in);
extern void func_0E4C48(int blend, const Vec4 *start, const Vec4 *end, float size, float growth, float framesA, float framesB, float turn, float spin, unsigned int color, float alpha, int mode, int texture, float rate, int unread, int alternate, int kind, unsigned int tint);
void func_190290(Actor *actor);
}

static inline float RandScaled(float scale)
{
    return rand() * (1.0f / 2147483648.0f) * scale;
}

static inline float RandRange(float low, float high)
{
    return low + RandScaled(high - low);
}

static inline void EmitTrail(const Vec4 *start, const Vec4 *end, float size, float growth, float length, float turn, unsigned int color, unsigned int tint)
{
    func_0E4C48(0, start, end, size, growth, length, length, turn, 0.0f, color, 1.0f, 1, 5, 0.0f, 1, 0, 0, tint);
}

void func_190290(Actor *actor)
{
    ActorState *state = actor->privateState;
    Matrix matrix;

    if (!state->pending) {
        return;
    }
    state->pending = 0;
    if (func_02A3F0(9)) {
        func_0744D8(actor, &state->effectTime);
    }
    if (actor->state == 8 || actor->state == 11 || actor->state == 9 || actor->state == 12 || actor->state == 13) {
        func_07CFB8(actor, state->spark, 61);
        func_18D850(state->spark, (1.0f / 25.0f));
    }
    if (actor->state == 14 || actor->state == 15) {
        for (unsigned int i = 0; i < 2; i++) {
            Emitter **emitters = &state->emitters[i * D_00223E58.count];
            Vec3 up;
            Vec4 position;
            Vec3 direction;

            func_07CFB8(actor, &matrix, D_00223E50[i]);
            float x = -matrix.row[2].x;
            float y = -matrix.row[2].y;
            float z = -matrix.row[2].z;
            up.x = matrix.row[1].x;
            up.y = matrix.row[1].y;
            up.z = matrix.row[1].z;
            matrix.row[2].x = up.x;
            matrix.row[2].y = up.y;
            matrix.row[2].z = up.z;
            matrix.row[1].x = x;
            matrix.row[1].y = y;
            matrix.row[1].z = z;
            matrix.row[3].x += x * 0.05f;
            matrix.row[3].y += y * 0.05f;
            matrix.row[3].z += z * 0.05f;
            if (!state->initialized) {
                func_0E88A8(emitters, &D_00223E58, &matrix, 1, 1, 1);
            }
            for (unsigned int j = 0; j < D_00223E58.count; j++) {
                Emitter *emitter = emitters[j];

                if (emitter != 0) {
                    emitter->source = &matrix;
                    func_0E8C08(emitter);
                }
            }

            float size = RandRange(0.1f, 0.3f);
            float length = RandRange(4.0f, 6.0f);
            float turn = RandRange(-(0.41887906f * STEP), (0.41887906f * STEP));
            position.w = 1.0f;
            float pitch = RandRange(-0.7853982f, 0.7853982f);
            float distance = RandRange((1.0f / 25.0f), (0.16666667f * STEP));
            float roll = RandScaled(2.0f) * 3.1415927f;
            direction.x = cosf(roll);
            direction.z = sinf(roll);
            float radius = sinf(pitch) * distance;
            direction.x *= radius;
            direction.z *= radius;
            direction.y = cosf(pitch) * distance;
            func_125D40(&position, &matrix, &direction);
            const Vec4 *start = &matrix.row[3];
            if (actor->state == 15) {
                const Vec2 *offset = &state->offset;
                float scale = 0.32f;

                position.x += offset->x * scale;
                position.z += offset->y * scale;
                position.y += state->height;
            }
            EmitTrail(start, &position, size, -state->speed, length, turn, 0xFF204080, 0xFFFFFFFF);
        }
        state->initialized = 1;
    }
}
