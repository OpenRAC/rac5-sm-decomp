/* USA LEVEL_01.REL, gnu-ee-trial-divpad / gnu-ee-trial, -O2 -G0.
 * 672/708 linked bytes, 169 differing words, first difference +0x0.
 * Reopening condition: Compare source-level lifetimes for the two vectors across random draws and the emitter call.
 */

/* ShieldCharger cleanup callback. Spawn the burst before stopping the
 * emitters and releasing the active sound handle. */
typedef struct ShieldBurstPoint {
    float x, y, z;
} ShieldBurstPoint;

typedef struct ShieldEmitter {
    char data[0x28];
} ShieldEmitter;

typedef struct ShieldChargerState {
    char pad_00[4];
    ShieldEmitter emitters[4];
    char pad_A4[0x106C - 0xA4];
    unsigned int color;
    char pad_1070[0xC];
    char *voice;
} ShieldChargerState;

typedef struct ShieldCharger {
    char pad_00[0x30];
    ShieldBurstPoint position;
    char pad_3C[0x1C];
    ShieldChargerState *state;
} ShieldCharger;

extern int D_00208C78;
extern float D_003970EC;
extern int rand(void);
extern float cosf(float value);
extern float sqrtf(float value);
extern void func_0E5850(int emitter, const ShieldBurstPoint *position,
                       const ShieldBurstPoint *direction, unsigned int color,
                       int option_a, int option_b, float size_a, float size_b,
                       float rate, float lifetime, float scale, float factor);
extern void func_03C190(void);
extern void func_097620(char *emitter);
extern void func_080B38(char *voice);

void func_1A7780(ShieldCharger *object)
{
    ShieldChargerState *state = object->state;
    unsigned int i;

    for (i = 0; i < 100; ++i) {
        ShieldBurstPoint direction, position;
        float angle, x, y, radial, size, lifetime;

        direction.z = (float)rand() * (1.0f / 1073741824.0f) - 1.0f;
        angle = (float)rand() * (3.1415927f / 1073741824.0f) - 3.1415927f;
        x = cosf(angle);
        y = sqrtf(1.0f - x * x);
        if (angle < 0.0f)
            y = -y;
        radial = sqrtf(1.0f - direction.z * direction.z);
        direction.x = x * radial;
        direction.y = y * radial;
        position.x = direction.x + object->position.x;
        position.y = direction.y + object->position.y;
        position.z = direction.z + object->position.z;

        size = (float)rand() * (1.0f / 2147483648.0f) * 0.09f + 0.01f;
        lifetime = (float)rand() * (1.0f / 2147483648.0f) * 15.0f + 15.0f;
        func_0E5850(D_00208C78, &position, &direction, state->color, 0, 0,
                    size, 0.0f, 0.003f, lifetime, 1.0f, D_003970EC);
    }
    func_03C190();
    for (i = 0; i < 4; ++i)
        func_097620(state->emitters[i].data);
    if (state->voice) {
        func_080B38(state->voice);
        state->voice = 0;
    }
}
