/* Local USA REL link with pinned emits 1016 of 1036 bytes.
 * The first difference is +0x8.
 * Revisit the camera matrix copy once local bindings and the actor callback dispatcher are reconciled.
 */
/* Initializes the actor's camera transform and timing state. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct Actor Actor;

typedef struct {
    char pad00[4];
    const Vec4 *points;
} Path;

typedef struct {
    char pad00[8];
    const Path *path;
    const Actor *target;
    Vec3 nextPoint;
    char pad1C[2];
    unsigned char useCameraTransform, pathIndex;
    char pad20[4];
    float seconds;
} Setup;

typedef struct {
    Vec3 savedForward;
    Vec3 savedPosition;
    float step;
    unsigned char resetPlayer;
} CameraState;

struct Actor {
    Matrix matrix;
    char pad40[5];
    unsigned char initialized, transition;
    char pad47[0xD];
    Setup *setup;
    CameraState *camera;
    char pad5C[0x14];
    float time;
};

extern char D_00221EC0[];
extern const Vec3 D_00206D08;

extern int func_067940(char *player);
extern void func_067800(char *player, int flag);
extern Matrix *func_001370(float *a, float *b, int slot, int actor);
extern void func_001088(
    int index, int callback, int argument);
extern unsigned int func_003450(void);
extern void func_080C60(unsigned int value);
extern float sqrtf(float);

static __inline__ void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-07f)) {
        float scale = 1.0f / sqrtf(squared);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_1570F0(Actor *actor)
{
    Setup *setup;
    CameraState *state;
    Matrix *matrix = &actor->matrix;

    if (actor->initialized)
        return;

    setup = actor->setup;
    state = actor->camera;
    if (func_067940(D_00221EC0)) {
        func_067800(D_00221EC0, 0);
        state->resetPlayer = 1;
    } else {
        func_001088(
            0, (int)func_001370, (int)actor);
    }
    actor->time = 0.0f;
    actor->initialized = 1;

    if (setup->path != 0) {
        matrix->position.xyz = setup->path->points[0].xyz;
        setup->nextPoint = setup->path->points[1].xyz;
        setup->pathIndex = 0;
    }

    if (setup->useCameraTransform) {
        const Matrix *current;

        state->savedForward = matrix->forward.xyz;
        state->savedPosition = matrix->position.xyz;
        current = (const Matrix *)func_003450();
        matrix->forward = current->forward;
        matrix->right = current->right;
        matrix->up = current->up;
        matrix->position = current->position;
        state->step = 1.0f / (setup->seconds * 30.0f);
        actor->transition = 1;
    } else {
        const Actor *target = setup->target;
        if (target != 0) {
            matrix->forward.xyz.x = target->matrix.position.xyz.x - matrix->position.xyz.x;
            matrix->forward.xyz.y = target->matrix.position.xyz.y - matrix->position.xyz.y;
            matrix->forward.xyz.z = target->matrix.position.xyz.z - matrix->position.xyz.z;
            Normalize(&matrix->forward.xyz);
            matrix->forward.w = 0.0f;
            Cross(&matrix->right.xyz, &D_00206D08, &matrix->forward.xyz);
            matrix->right.w = 0.0f;
            Normalize(&matrix->right.xyz);
            Cross(&matrix->up.xyz, &matrix->forward.xyz, &matrix->right.xyz);
            matrix->up.w = 0.0f;
        }
        actor->transition = 0;
    }
    func_080C60(0);
}
