/* Updates the actor's effects, sampling at most three launch directions.
 * Pending the first pinned link. Check the two square-root paths and the effect helper ABI.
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
    char pad00[0x66];
    unsigned char alternate;
    unsigned char tick;
    unsigned char launchEnabled;
} ActorState;

typedef struct {
    Mat4 transform;
    char pad40[0x58 - 0x40];
    ActorState *privateState;
} Actor;

typedef struct Spawn Spawn;

extern const int D_00238F68[];
extern const int D_00238F58[];
extern const float D_00238F78[];
extern const float D_00238F90[];

extern float func_07CD98(Actor *actor, Mat4 *matrix, int index);
extern void func_162B90(Actor *actor, const Vec3 *axis, const Vec3 *origin,
                        int alternate, float time);
extern void func_161C50(Actor *actor, Mat4 *matrix);
extern float func_07CC90(Actor *actor, Mat4 *matrix, int index);
extern void func_123310(Mat4 *out, Mat4 *a, const Mat4 *b);
extern Spawn *func_1BFB10(int config, int parameter, int index, int transform, int direction);
extern void func_1629A8(int actor, int transform);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

void func_1619C8(Actor *actor)
{
    ActorState *state = actor->privateState;
    Mat4 basis;
    Mat4 launch;
    Vec3 direction;
    unsigned int i;

    func_07CD98(actor, &basis, 0);
    func_162B90(actor, &basis.row[0].vector, &basis.row[3].vector,
                state->alternate != 0, (float)state->tick / 30.0f);
    func_161C50(actor, &basis);

    if (state->launchEnabled != 0) {
        for (i = 0; i < 3; i++) {
            float angle, cosine, sine, radius;

            func_07CC90(actor, &launch, D_00238F68[i]);
            func_123310(&launch, &launch, &actor->transform);

            direction.z = (float)rand() * 9.3132257e-10f - 1.0f;
            angle = (float)rand() * (3.1415927f / 1073741824.0f) - 3.1415927f;
            cosine = cosf(angle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            radius = sqrtf(1.0f - direction.z * direction.z);
            direction.y = sine * radius;
            direction.x = cosine * radius;

            if (func_1BFB10((int)D_00238F90, (int)D_00238F78, D_00238F58[i],
                            (int)&launch, (int)&direction) != 0)
                break;
        }
        func_07CC90(actor, &launch, D_00238F68[0]);
        func_123310(&launch, &launch, &actor->transform);
        func_1629A8((int)actor, (int)&launch);
    }
}
