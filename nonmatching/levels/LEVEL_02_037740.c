/* Rykan V, pinned: 1388/1452 bytes, first difference +0x8.
 * Recover the lifetimes of sweeps and bounds with the four-argument contract and all three return paths preserved.
 */

typedef struct GridNode GridNode;

typedef struct {
    char pad00[0x0C];
    unsigned int mask80;
    unsigned int mask100;
    unsigned int mask200;
    char pad18[0x1C];
} ModelPart;

typedef struct {
    char pad00[4];
    ModelPart *parts;
    char pad08[0x37];
    unsigned char flags;
} Model;

struct GridNode {
    GridNode *next;
    char pad04[0x0B];
    unsigned char pool;
    void *mesh;
    GridNode **link;
};

typedef struct Object Object;

typedef struct {
    char pad00[4];
    GridNode grid;
    float axis[3];
    float angle;
    float position[3];
    float velocity[3];
} State;

struct Object {
    float value[16];
    Model *model;
    unsigned char part;
    char pad45[0x13];
    State *state;
    char pad5c[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x14];
    float volume, pitch, minimum, maximum;
} Sound;

typedef struct {
    float normal[3];
    int surface;
    Object *object;
    int kind;
    int other[2];
} SweepResult;

extern const float D_0022CDF8[3];
extern const float D_0022CE08[3];
extern Sound *D_0024A5E0;
extern void func_037E50(float *object, float *position, float *probe);
extern int func_037ED8(void *object, int unused, float *start, float *end, float *hit, void *result);
extern int func_038218(char *object, const int *kinds, unsigned int count);
extern void func_0380B8(Object *object, State *state, SweepResult *result, float *hit,
                         float *end, float *start, int floor);
extern int func_038330(Object *object, State *state);
extern void func_038800(char *object, char *state);
extern void func_0872A0(Object *object, int sound, void *handle, int loop, int c4, int b1,
                        unsigned char priority, int b0, float f0, float f1, float f2, float f3);
extern char D_00246BF8[][0x68];
extern int func_088610(void *lower, void *upper, void *mesh);
extern void func_09BC40(void *pool, void *node, float *lower, float *upper, unsigned int flags);

static inline void Unlink(GridNode *node)
{
    if (node->link != 0) {
        *node->link = node->next;
        if (node->next != 0)
            node->next->link = node->link;
        node->link = 0;
    }
}

int func_037740(Object *object, const int *excluded, unsigned int count, Object **other)
{
    State *state = object->state;
    SweepResult collision;
    float hit[4], end[4], start[4];
    float lower[4], upper[4];
    float length;
    float *matrix = object->value;
    int result = 0;
    int i;
    Model *model;
    ModelPart *part;
    unsigned int flags;

    func_037E50(matrix, state->position, start);
    for (i = 0; i < 3; ++i)
        state->position[i] += state->velocity[i];
    func_037E50(matrix, state->position, end);

    if (func_037ED8(object, (int)state, start, end, hit, &collision)) {
        if (other != 0 && collision.kind == 2)
            *other = collision.object;
        if (0.9f <= collision.normal[1]) {
            if (collision.kind == 2 && !func_038218((char *)collision.object, excluded, count)) {
                func_0380B8(object, state, &collision, hit, end, start, 1);
                state->position[0] = end[0];
                state->position[2] = end[2];
                func_038330(object, state);
                return 0;
            }
            for (i = 0; i < 3; ++i) {
                matrix[12 + i] = hit[i];
                state->velocity[i] = D_0022CDF8[i];
                matrix[4 + i] = D_0022CE08[i];
            }
            matrix[8] = matrix[1] * matrix[6] - matrix[2] * matrix[5];
            matrix[9] = matrix[2] * matrix[4] - matrix[0] * matrix[6];
            matrix[10] = matrix[0] * matrix[5] - matrix[1] * matrix[4];
            length = matrix[8] * matrix[8] + matrix[9] * matrix[9] + matrix[10] * matrix[10];
            if (!(length < 2.3841858e-7f)) {
                float inverse = 1.0f / __builtin_sqrtf(length);
                matrix[8] *= inverse;
                matrix[9] *= inverse;
                matrix[10] *= inverse;
            }
            matrix[0] = matrix[5] * matrix[10] - matrix[6] * matrix[9];
            matrix[1] = matrix[6] * matrix[8] - matrix[4] * matrix[10];
            matrix[2] = matrix[4] * matrix[9] - matrix[5] * matrix[8];
            if (D_0024A5E0 != 0) {
                Sound *sound = D_0024A5E0;
                func_0872A0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                             sound->volume, sound->pitch, sound->minimum, sound->maximum);
            }
            func_038800((char *)object, (char *)state);
            return 1;
        }
        if (collision.normal[0] * state->velocity[0] +
            collision.normal[1] * state->velocity[1] +
            collision.normal[2] * state->velocity[2] < 0.0f) {
            result = 2;
            func_0380B8(object, state, &collision, hit, end, start, 0);
        }
    }

    state->position[0] = end[0];
    state->position[2] = end[2];
    if (!func_038330(object, state))
        for (i = 0; i < 3; ++i)
            matrix[12 + i] = state->position[i];
    state->velocity[1] -= 0.01088889f;
    model = object->model;
    part = &model->parts[object->part];
    flags = (object->flags & 0x1420) | 1;
    if (part->mask80)
        flags |= 0x80;
    if (part->mask100)
        flags |= 0x100;
    if (part->mask200)
        flags |= 0x200;
    if (model->flags == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    if (func_088610(lower, upper, state->grid.mesh)) {
        unsigned int pool = upper[0] - lower[0] > 8.0f || upper[2] - lower[2] > 8.0f;
        Unlink(&state->grid);
        state->grid.pool = pool;
        func_09BC40(D_00246BF8[pool], &state->grid, lower, upper, flags | 0x10);
    } else {
        Unlink(&state->grid);
    }
    return result;
}
