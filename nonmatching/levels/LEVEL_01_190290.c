/* Consumes the actor's pending effect and updates both emitters in states 14 and 15.
 * Pending the first pinned link. Verify matrix lifetimes and the mixed argument banks.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 vector;
    float w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Mat4;

typedef struct {
    char pad00[0x2C];
    unsigned int count;
} EmitterConfig;

typedef struct {
    char pad00[0x40];
    Mat4 *source;
} Emitter;

typedef struct SparkActor SparkActor;

typedef struct {
    char pad00[0x468];
    Emitter *emitters[8];
    float offsetX;
    float offsetZ;
    float offsetY;
    char pad494[4];
    float pitch;
    char pad49C[8];
    SparkActor *spark;
    char pad4A8[0x4F4 - 0x4A8];
    float effectTime;
    char pad4F8[2];
    unsigned char initialized;
    unsigned char pending;
} ActorState;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x58 - 0x46];
    ActorState *privateState;
} Actor;

extern const int D_00223E50[];
extern EmitterConfig D_00223E58;

extern int func_02A3F0(unsigned int bit);
extern void func_0744D8(Actor *actor, float *effectTime);
extern float func_07CFB8(int actor, int matrix, int index);
extern void func_18D850(SparkActor *spark, float time);
extern int func_0E88A8(Emitter **out, EmitterConfig *config, Mat4 *source,
                       int count, int flagA, int flagB);
extern void func_0E8C08(Emitter *emitter);
extern void func_125D40(Vec3 *out, const Mat4 *matrix, const Vec3 *in);
extern void func_0E4C48(int mode, const Vec4 *origin, const Vec4 *position, unsigned int color,
                        float size, float pitch, float width, float height, float spread,
                        float rotation, float intensity, int a4, int a5, float opacity,
                        int a6, int a7, int a8, unsigned int mask);
extern int rand(void);
extern float sinf(float x);
extern float cosf(float x);

static inline float randomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

void func_190290(Actor *actor)
{
    ActorState *state = actor->privateState;
    unsigned int count;
    unsigned int i;
    Mat4 matrix;

    if (!state->pending)
        return;
    state->pending = 0;
    if (func_02A3F0(9))
        func_0744D8(actor, &state->effectTime);

    if (actor->state == 8 || actor->state == 11 || actor->state == 9 ||
        actor->state == 12 || actor->state == 13) {
        func_07CFB8((int)actor, (int)state->spark, 61);
        func_18D850(state->spark, 0.033333335f);
    }

    if ((unsigned int)(actor->state - 14) >= 2)
        return;

    count = D_00223E58.count;
    for (i = 0; i < 2; i++) {
        Emitter **emitters = &state->emitters[i * count];
        Vec4 position;
        Vec3 direction;
        Vec3 forward;
        Vec3 up;
        float size, width, spread, yaw, distance, roll, radial;

        func_07CFB8((int)actor, (int)&matrix, D_00223E50[i]);
        forward.x = -matrix.row[2].vector.x;
        forward.y = -matrix.row[2].vector.y;
        forward.z = -matrix.row[2].vector.z;
        up = matrix.row[1].vector;
        matrix.row[3].vector.x += forward.x * 0.05f;
        matrix.row[3].vector.y += forward.y * 0.05f;
        matrix.row[3].vector.z += forward.z * 0.05f;
        matrix.row[2].vector = up;
        matrix.row[1].vector = forward;

        if (state->initialized == 0)
            func_0E88A8(emitters, &D_00223E58, &matrix, 1, 1, 1);
        if (count != 0) {
            unsigned int currentCount = D_00223E58.count;
            unsigned int j = 0;

            do {
                Emitter *emitter = emitters[j];

                if (emitter != 0) {
                    emitter->source = &matrix;
                    func_0E8C08(emitter);
                }
            } while (++j < currentCount);
        }

        size = randomUnit() * 0.20000002f + 0.1f;
        width = randomUnit();
        width = width + width + 5.0f;
        spread = randomUnit() * 0.837758124f - 0.418879062f;
        yaw = randomUnit() * 1.5707964f - 0.7853982f;
        distance = randomUnit() * 0.13333334f + 0.033333335f;
        roll = randomUnit();
        roll = (roll + roll) * 3.1415927f;

        position.w = 1.0f;
        direction.x = cosf(roll);
        direction.z = sinf(roll);
        radial = sinf(yaw) * distance;
        direction.z *= radial;
        direction.x *= radial;
        direction.y = cosf(yaw) * distance;
        func_125D40(&position.vector, &matrix, &direction);

        if (actor->state == 15) {
            position.vector.x += state->offsetX * 0.26666668f;
            position.vector.z += state->offsetZ * 0.26666668f;
            position.vector.y += state->offsetY;
        }

        func_0E4C48(0, &matrix.row[3], &position, 0xFF204080U,
                    size, -state->pitch, width, width, spread, 0.0f, 1.0f,
                    1, 5, 0.0f, 1, 0, 0, 0xFFFFFFFFU);
    }
    state->initialized = 1;
}
