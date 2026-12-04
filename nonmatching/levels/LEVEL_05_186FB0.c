/* USA LEVEL_05 0x186FB0, pinned / gnu-ee-trial, -O2 -G0.
 * 468/500 linked bytes. The first word differs in entry scheduling.
 * Recover the planar vector and local-copy lifetimes around both sqrtf calls. */

struct Volume084890;

typedef struct {
    struct Volume084890 *volume;
} Config;

typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3c[0x18];
    Config *config;
} Object;

typedef struct {
    char pad00[0x20];
    float forward[4];
    float position[4];
    char pad40[0x230];
    float lead;
} Player;

extern Player D_00220E40;
extern int func_082210(struct Volume084890 *volume, float *position);
extern float sqrtf(float value);
extern float fabsf(float value);

void func_186FB0(Object *object, float *position, float *direction, float *distance)
{
    float projected[4];
    float dx, dz, len, inverse;

    projected[0] = D_00220E40.position[0];
    projected[1] = D_00220E40.position[1];
    projected[2] = D_00220E40.position[2];
    projected[3] = D_00220E40.position[3];
    if (D_00220E40.lead >= 0.01f) {
        projected[0] += D_00220E40.forward[0] * 3.0f;
        projected[2] += D_00220E40.forward[2] * 3.0f;
    }
    func_082210(object->config->volume, projected);
    position[0] = projected[0];
    position[1] = 26.876f;
    position[2] = projected[2];

    if (direction != 0) {
        dx = projected[0] - object->position[0];
        dz = projected[2] - object->position[2];
        len = sqrtf(dx * dx + dz * dz);
        if (fabsf(len) <= 0.00001f) {
            direction[1] = 0.0f;
            direction[0] = 0.0f;
        } else {
            inverse = 1.0f / len;
            direction[0] = dx * inverse;
            direction[1] = dz * inverse;
        }
        if (distance != 0) {
            *distance = len;
        }
    } else if (distance != 0) {
        dx = projected[0] - object->position[0];
        dz = projected[2] - object->position[2];
        *distance = sqrtf(dx * dx + dz * dz);
    }
}
