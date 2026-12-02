/* USA LEVEL_10.REL [0x1B2328, 0x1B264C).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_10: 808/804 linked bytes, 156 differing words,
 * first differing word +0x0.
 *
 * Retry: Recover the impact-point and effect-record lifetimes to remove the extra save, and
 * recheck the two rand and sqrtf import sites.
 */

typedef struct Object Object;

typedef struct {
    char pad00[0x24];
    unsigned int count;
} Overlay;

typedef struct {
    char pad00[4];
    unsigned int tag;
    char pad08[0x14];
    Overlay *overlay;
} Header;

typedef struct {
    char pad00[4];
    Header *header;
    char pad08[0x2C];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
} Type;

typedef struct {
    int kind;
    float position[3];
    float offset[3];
    unsigned int color;
} Effect;

typedef struct {
    char pad00[0x7C4];
    Effect effect;
    int mode;
    float timer;
    char pad7EC[0x10];
    float effectOffset[3];
} State;

struct Object {
    float transform[16];
    Type *type;
    unsigned char model;
    char pad45[0x13];
    State *state;
};

extern short D_002308A0[];
extern void *D_00211A74;
extern float D_00230918;

extern int rand(void);
extern void func_1B34D8(char *object, char *member, unsigned int slot, short value);
extern void func_11FBB0(float *out, float first, float second);
extern void func_1B4400(void *pool, Effect *effect, float scale);
extern void func_1B21F8(Object *obj, float *point, float intensity);
extern void func_1224C0(float *out, const float *matrix);
extern void func_123D68(float *out, const float *matrix, const float *point);

int func_1B2328(Object *obj, int element, int hitClass, float *point, void *hitContext, Object *attacker)
{
    Header *header = obj->type->models[obj->model].header;
    State *state;

    if (header->tag != 0x10000006u)
        return 0;

    state = obj->state;
    switch (element) {
    case 0:
    case 5:
    case 9:
        {
            Overlay *overlay = obj->type->models[obj->model].header->overlay;
            unsigned int i;
            if (overlay == 0)
                return 0;
            for (i = 0; i < 10; ++i) {
                unsigned int slot = (unsigned int)(rand() >> 2) % overlay->count;
                func_1B34D8((char *)obj, (char *)overlay, slot, D_002308A0[hitClass]);
            }
            if (state->effect.color != 0) {
                state->effect.offset[0] = state->effectOffset[0];
                state->effect.offset[1] = state->effectOffset[1];
                state->effect.offset[2] = state->effectOffset[2];
                for (i = 0; i < 3; ++i) {
                    float seed = (float)rand();
                    float quotient = (float)(int)(seed * 7.8263788e-6f);
                    float phase = (seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f;
                    func_11FBB0(state->effect.position, seed, __builtin_fabsf(phase));
                    func_1B4400(D_00211A74, &state->effect, D_00230918);
                }
            }
        }
        break;
    default:
        {
            float inverse[16];
            float *position = state->effect.position;
            float lengthSquared;
            if (point == 0 && attacker != 0)
                point = &attacker->transform[12];
            func_1B21F8(obj, point, (float)D_002308A0[hitClass] / 30000.0f);
            func_1224C0(inverse, obj->transform);
            func_123D68(position, inverse, point);
            lengthSquared = position[0] * position[0] + position[1] * position[1] + position[2] * position[2];
            if (!(lengthSquared < 2.3841858e-7f)) {
                float inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
                position[0] *= inverseLength;
                position[1] *= inverseLength;
                position[2] *= inverseLength;
            }
            state->timer = 0.0f;
            state->mode = 3;
        }
        break;
    }
    return 0;
}
