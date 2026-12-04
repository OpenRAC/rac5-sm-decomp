/* USA LEVEL_01:142028 under pinned / gnu-ee-trial (-quiet -O2 -G0).
 * 928 of 916 bytes, 220 differing words from +0x0.
 * Reopen with the original collision-result and transform layouts. Retail
 * passes a stack transform through the child record during the update.
 */

/* Agent Rocket update. The collision query excludes its own effect record. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 basis[3];
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x24];
    unsigned int signature;
} Class;

typedef struct {
    char pad_00[0x40];
    Class *type;
} Target;

typedef struct {
    char pad_00[0xC];
    unsigned short flags;
    char pad_0E[0x30 - 0xE];
    float vector[3];
    char pad_3C[4];
    Matrix *transform;
} Effect;

typedef struct {
    Effect *query_effect;
    Effect *effects[4];
} State;

typedef struct {
    Matrix matrix;
    char pad_40[0x58 - 0x40];
    State *state;
    char pad_5C[0x70 - 0x5C];
    float elapsed;
} Obj;

typedef struct {
    char pad_00[0x10];
    Target *target;
    int kind;
} Hit;

extern float D_00217E98[];
extern float D_0021BD38[];
extern float func_01F918(float *result, char *hit, float *start, float length,
                         int mask, int option, int mode);
extern void func_1426A0(Obj *obj, State *state);
extern void func_0E8C08(Effect *effect);
extern void func_0DB228(int kind, const Vec4 *position, const Vec4 *axis,
                        unsigned int color, unsigned int alternate_color,
                        float a, float b, float c, float d, float angle,
                        Obj *obj, int mode, int tag);
extern int rand(void);

void func_142028(Obj *obj)
{
    State *state = obj->state;
    Vec4 *axis = &obj->matrix.basis[2];
    Vec4 *position = &obj->matrix.position;
    Matrix transform;
    Vec4 inward;
    Vec4 velocity;
    float result[4];
    Hit hit;
    float distance;
    float angle;
    unsigned int i;

    position->x += axis->x * (2.0f / 3.0f);
    position->y += axis->y * (2.0f / 3.0f);
    position->z += axis->z * (2.0f / 3.0f);
    obj->elapsed += 1.0f / 30.0f;

    if (obj->elapsed >= 10.0f) {
        func_1426A0(obj, state);
        return;
    }

    distance = 0.1f;
    if (state->query_effect != 0) {
        state->query_effect->flags |= 8;
        distance = func_01F918(result, (char *)&hit, &position->x, 0.1f, 0x68, 0, 0);
        state->query_effect->flags &= ~8;
    }

    if (distance != 0.1f) {
        if (hit.kind == 2) {
            unsigned int signature = hit.target->type->signature;

            if (signature == 0x462E4E09 || signature == 0x36919224)
                return;
        }
        func_1426A0(obj, state);
        return;
    }

    transform = obj->matrix;
    transform.position.x += axis->x * -0.2f;
    transform.position.y += axis->y * -0.2f;
    transform.position.z += axis->z * -0.2f;
    inward.x = -D_00217E98[0];
    inward.y = -D_00217E98[1];
    inward.z = -D_00217E98[2];
    for (i = 0; i < 4; ++i) {
        Effect *effect = state->effects[i];

        if (effect != 0) {
            effect->transform = &transform;
            effect->vector[0] = inward.x;
            effect->vector[1] = inward.y;
            effect->vector[2] = inward.z;
            func_0E8C08(effect);
        }
    }

    inward.x = -D_00217E98[0];
    inward.y = -D_00217E98[1];
    inward.z = -D_00217E98[2];
    velocity.x = D_00217E98[0] * -0.7f;
    velocity.y = D_00217E98[1] * -0.7f;
    velocity.z = D_00217E98[2] * -0.7f;
    angle = ((float)rand() * 0x1p-31f) * 6.28318548202514648f
            - 3.14159274101257324f;
    func_0DB228(0, &velocity, &inward, 0x99FFFFFF, 0, 1.0f / 6.0f,
                D_0021BD38[3], 0.4f, 0.001f, angle, obj, 3, 14);
}
