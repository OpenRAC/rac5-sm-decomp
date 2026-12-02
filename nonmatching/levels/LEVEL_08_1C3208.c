/* USA LEVEL_08_1C3208, 2 December 2026.
 * gnu-ee-trial links 764/780 bytes with 112 differing words from +0x28.
 * The named sound import is displaced from its retail site.
 * Reopen with the original case dispatch and countdown lifetimes.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float basis[9];
    Vec3 position;
    float cone_cosine;
    float scale;
    float opacity;
    const float *parameters;
} Effect;

typedef struct {
    char data[0x1C];
} EffectState;

typedef struct Object Object;
typedef struct {
    int choice[4];
    char pad_10[0xC];
    void *start_region;
    Object *controller;
    void *finish_region;
    char pad_28[4];
    void *activation_region;
} Links;

typedef struct {
    Object *spawned[6];
    unsigned int count;
    int choice_count;
    char pad_20[4];
    EffectState effect;
    char pad_40[0x14];
    unsigned char active;
} State;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[9];
    unsigned char mode;
    unsigned char interval;
    char pad_47[0xD];
    Links *links;
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

extern Object D_002843D0;
extern const float D_00271928[];
extern const float D_003E8940[];
extern void *D_00251EA4;
extern unsigned int D_0023CB38;

extern int rand(void);
extern int func_08C780(void *region, const Vec3 *point);
extern void func_178460(char *record, unsigned char value);
extern void func_178498(Object *object);
extern Object *func_1C0A58(Links *links, int choice);
extern void func_134E20(float *basis, const Object *object);
extern void func_22D3C8(EffectState *out, Effect *record, int count, float first, float last);
extern int SND_PlayPositionalSound(void *sound, const Vec3 *point, float volume,
                                  void *out, unsigned int id)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_1C3208(Object *object)
{
    Links *links = object->links;
    State *state = object->state;
    Object *controller;
    Object *spawned;
    unsigned int i;
    int choice;
    Effect effect;

    switch (object->mode) {
    case 0:
        controller = links->controller;
        if (func_08C780(links->activation_region, &D_002843D0.position)) {
            if (!state->active) {
                func_178460((char *)controller, 1);
                state->active = 1;
            }
        } else if (state->active) {
            func_178498(controller);
            state->active = 0;
        }
        if (func_08C780(links->start_region, &D_002843D0.position)) {
            func_178498(controller);
            object->mode = 1;
            state->active = 0;
        }
        break;

    case 1:
    case 3:
        if (links->controller->mode == 3) {
            object->mode = 2;
            break;
        }
        for (i = 0; i < state->count; ++i) {
            if (state->spawned[i]->flags & 6) {
                --state->count;
                state->spawned[i] = state->spawned[state->count];
                --i;
            }
        }
        if (state->count < 6) {
            object->timer -= 1.0f;
            if (object->timer < 0.0f) {
                object->timer = D_00271928[object->interval];
                choice = state->choice_count;
                if (choice != 0) {
                    choice = rand() % choice;
                }
                spawned = func_1C0A58(links, links->choice[choice]);
                if (spawned != 0) {
                    SND_PlayPositionalSound(D_00251EA4, &spawned->position,
                                            0.0f, 0, D_0023CB38);
                    func_134E20(effect.basis, spawned);
                    effect.position.x = spawned->position.x;
                    effect.position.y = spawned->position.y + 1.0f;
                    effect.position.z = spawned->position.z;
                    effect.parameters = D_003E8940;
                    effect.cone_cosine = 0.8660254f;
                    effect.scale = 0.5f;
                    effect.opacity = 1.0f;
                    func_22D3C8(&state->effect, &effect, 100, 0.0f, 0.0f);
                    state->spawned[state->count] = spawned;
                    ++state->count;
                }
            }
        }
        break;

    case 2:
        if (links->controller->mode == 1 &&
            func_08C780(links->finish_region, &D_002843D0.position)) {
            object->mode = 3;
        }
        break;
    }
}
