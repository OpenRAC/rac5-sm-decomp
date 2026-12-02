/* USA LEVEL_01.REL [0x16A780, 0x16AA44), facing and particle update.
 * The divpad route emits 660 of 708 bytes, with the first difference at +0x0.
 * Determine which work vectors are live across normalization and effect calls.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char reserved_00[0x20];
    Vec3 forward;
    unsigned char reserved_2c[4];
    Vec3 position;
} CameraView;

typedef struct {
    unsigned char reserved_00[0x138];
    float lifetime;
    int angle;
    unsigned int camera_index;
} FacingState;

typedef struct {
    unsigned char reserved_00[0x30];
    Vec3 position;
    unsigned char reserved_3c[0x1C];
    FacingState *state;
    unsigned char reserved_5c[0x14];
    float effect_timer;
} FacingObject;

typedef struct {
    Vec3 origin;
    float field_0c;
    float field_10;
    Vec3 direction;
    float field_20;
    const float *parameters;
} FacingEffect;

extern CameraView D_00217DC0;
extern int D_00207680;
extern const float D_00220558[];
extern void func_001000(unsigned int);
extern CameraView *func_0011D8(void);
extern void func_169A80(FacingObject *object, float elapsed);
extern void func_0FD168(int handle, const FacingEffect *effect, int count,
                        float first, float second);
extern void func_07C670(FacingObject *object, int reason);
extern float sqrtf(float);

void func_16A780(FacingObject *object, float elapsed)
{
    FacingState *state = object->state;
    const CameraView *camera;
    Vec3 delta;
    float length_squared;

    func_001000(state->camera_index);
    if (func_0011D8() != 0)
        camera = func_0011D8();
    else
        camera = &D_00217DC0;

    delta.x = object->position.x - camera->position.x;
    delta.y = object->position.y - camera->position.y;
    delta.z = object->position.z - camera->position.z;
    length_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (!(length_squared < 2.384185791015625e-7f)) {
        float inverse = 1.0f / sqrtf(length_squared);
        delta.x *= inverse;
        delta.z *= inverse;
        delta.y *= inverse;
    }

    if (delta.x * camera->forward.x + delta.y * camera->forward.y +
        delta.z * camera->forward.z > 0.875f) {
        func_169A80(object, elapsed);
        state->angle = (int)((unsigned int)state->angle - 150u);
        if (state->angle < 0)
            state->angle = (int)(2048u - (unsigned int)state->angle);
        if (D_00207680 >= 0 && object->effect_timer > 0.0f) {
            FacingEffect effect;
            effect.direction.x = -delta.x;
            effect.direction.y = -delta.y;
            effect.direction.z = -delta.z;
            effect.origin.x = object->position.x + effect.direction.x * 0.2f;
            effect.origin.y = object->position.y + effect.direction.y * 0.2f;
            effect.origin.z = object->position.z + effect.direction.z * 0.2f;
            effect.field_0c = 0.5f;
            effect.field_10 = 0.55f;
            effect.field_20 = 0.1f;
            effect.parameters = D_00220558;
            func_0FD168(D_00207680, &effect, 2, 0.0f, 0.0f);
        }
    }

    object->effect_timer -= 1.0f;
    state->lifetime -= 1.0f;
    if (state->lifetime < 0.0f)
        func_07C670(object, 1);
}
