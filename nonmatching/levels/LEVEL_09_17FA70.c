/* USA LEVEL_09.REL [0x17FA70, 0x17FBC8). GNU EE divpad link has the
 * expected 344 bytes and 15 differing words from +0x74. Reopen with a
 * measured source shape for the reciprocal scale and pointer return join.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad_00[0x30];
    Vec3 position;
} Model;

typedef struct {
    Model *model;
} State;

typedef struct {
    unsigned char pad_00[0x30];
    Vec3 position;
    unsigned char pad_3C[0x18];
    State *state;
} Object;

typedef struct {
    unsigned char pad_00[0x20];
    Vec3 direction;
    unsigned char pad_2C[4];
    Vec3 position;
} View;

extern View D_0021C8C0;
extern float sqrtf(float);

Model *func_17FA70(Object *object)
{
    State *state = object->state;
    Model *model = state->model;
    float delta[2];
    float squared;

    delta[0] = model->position.x - D_0021C8C0.position.x;
    delta[1] = model->position.z - D_0021C8C0.position.z;
    squared = delta[0] * delta[0] + delta[1] * delta[1];

    if (!(squared < 2.3841858e-7f)) {
        float scale = 1.0f / sqrtf(squared);

        delta[0] *= scale;
        delta[1] *= scale;
    }
    if (D_0021C8C0.direction.x * delta[0] + D_0021C8C0.direction.z * delta[1] >= 0.76794493f) {
        float dx, dz;

        model = state->model;
        dx = object->position.x - model->position.x;
        dz = object->position.z - model->position.z;
        if (dx * dx + dz * dz < 2.0f) {
            return model;
        }
    }
    return 0;
}
