/*
 * Sample the optional position, honor the inclusive animation window and
 * clear the pending spawn flag.
 * The pinned link produces 368 of 368 bytes with eight differing words,
 * first at +0xFC. Reopen with the lifetimes of the spawn vector and
 * matrix temporaries measured separately.
 */
typedef struct {
    unsigned char reserved_00[0x4c];
    float effect_position[3];
    unsigned char reserved_58[0x50];
    unsigned char pending;
    unsigned char position_sampled;
    unsigned char reserved_aa[3];
    unsigned char sample_position;
} ClankEffectState;

typedef struct {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[0x12];
    ClankEffectState *effect;
} ClankEffectActor;

typedef struct {
    float position[3];
    float minimum_size;
    float maximum_size;
    float *preset;
} ClankEffectSpawn;

extern float D_0020F720[4];
extern int D_001F2A04;
extern float func_079528(void *actor);
extern int func_0798C0(char *actor);
extern float func_079A38(void *actor, float *matrix, int joint);
extern void func_079B18(void *actor, float *position, int joint);
extern void func_1B6208(ClankEffectActor *actor, float *position);
extern void func_0F8A40(int handle, ClankEffectSpawn *spawn, int count,
                        float spread, float scale);

void func_1A0468(ClankEffectActor *actor)
{
    ClankEffectState *effect = actor->effect;
    float matrix[16];
    ClankEffectSpawn spawn;
    float progress;

    if (effect->pending == 0)
        return;

    if (effect->sample_position != 0) {
        func_079B18(actor, effect->effect_position, 2);
        effect->position_sampled = 1;
        func_1B6208(actor, effect->effect_position);
    }

    if (actor->state == 15 && func_0798C0((char *)actor) == 3) {
        progress = func_079528(actor);
        if (0.76666665f <= progress && progress <= 0.83333331f) {
            func_079A38(actor, matrix, 16);
            spawn.position[0] = matrix[12] + matrix[0] * 0.4f;
            spawn.position[1] = matrix[13] + matrix[1] * 0.4f;
            spawn.position[2] = matrix[14] + matrix[2] * 0.4f;
            spawn.preset = D_0020F720;
            spawn.minimum_size = spawn.maximum_size = 0.1f;
            func_0F8A40(D_001F2A04, &spawn, 3, 0.0f, 0.0f);
        }
    }

    effect->pending = 0;
}
