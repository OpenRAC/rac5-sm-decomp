/* LEVEL_01.REL:0x0127B0 applies an impulse to the current camera and updates its effect records. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char padding_00[0x30];
    Vec3 position;
} Camera;

typedef struct {
    float data[7];
    float remaining;
    float rate;
} Effect;

typedef struct {
    char padding_00[0x18];
    Vec3 displacement[2];
    char padding_30[0x10];
    Effect effects[8];
    int effect_count;
} CameraEffects;

extern CameraEffects D_0022F570;
extern char *func_0011D8(void);
extern int func_001020(void);
extern void func_011E10(float *, float *, float, float, float, float, float);
extern float sqrtf(float);

void func_0127B0(const Vec3 *origin, float inner, float outer, float push,
                 float first, float second, float duration)
{
    const Camera *camera = (const Camera *)func_0011D8();
    int index = func_001020();
    Vec3 delta, impulse;
    float distance;
    Effect *effect;
    int i;

    if (camera == 0)
        return;
    delta.x = camera->position.x - origin->x;
    delta.y = camera->position.y - origin->y;
    delta.z = camera->position.z - origin->z;
    distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (!(distance < outer))
        return;

    if (inner < distance)
        push *= 1.0f - (distance - inner) / (outer - inner);
    if (distance < 1.0000001111620804e-06f) {
        impulse.x = 0.0f;
        impulse.y = push;
        impulse.z = 0.0f;
    } else {
        float scale = push * (1.0f / sqrtf(distance));

        impulse.x = scale * delta.x;
        impulse.y = scale * delta.y;
        impulse.z = scale * delta.z;
    }
    D_0022F570.displacement[index].x += impulse.x;
    D_0022F570.displacement[index].y += impulse.y;
    D_0022F570.displacement[index].z += impulse.z;

    if (D_0022F570.effect_count == 8) {
        effect = &D_0022F570.effects[0];
        for (i = 1; i < 8; i++) {
            if (D_0022F570.effects[i].remaining < effect->remaining)
                effect = &D_0022F570.effects[i];
        }
    } else {
        i = D_0022F570.effect_count++;
        effect = &D_0022F570.effects[i];
    }

    /* Retail forwards the camera index in the pointer argument slot. */
    func_011E10(effect->data, (float *)index, inner, outer, first, second, duration);
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 18 isolated placements.
 * Representative body 648/624 bytes, 136 differing words, first difference +0x54.
 * Remaining work
 * Review the index-to-pointer call edge and establish per-module camera helper bindings.
 */
