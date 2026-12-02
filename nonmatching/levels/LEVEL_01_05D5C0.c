/* USA LEVEL_01.REL [0x05D5C0, 0x05D980).
 * pinned/gnu-ee-trial. Linked body 948 B, retail body 960 B.
 * 239 differing words, first difference +0x4.
 * -quiet -O2 -G0. 15 reviewed placements.
 * Recover the original lifetimes of the repeated interpolation constants and state base
 * before measuring a different source shape.
 */
typedef struct {
    float start, current;
    int flags;
    float step, factor, limit;
} Interpolator;

struct SoundObject {
    char pad_00[0x14];
    float ratios[4];
};

struct Voice;
struct Sound;

struct CallbackObject;
typedef void (*ObjectCallback)(struct CallbackObject *);

struct ObjectNode {
    char pad_00[0xe0];
    ObjectCallback callback;
};

struct CallbackObject {
    char pad_00[0x48];
    struct ObjectNode *node;
};

struct SoundSet {
    struct Sound *entries[8];
    unsigned char category[8];
};

struct SoundOwner {
    char pad_00[0x54];
    struct SoundSet *set;
};

struct Player {
    char pad_00[0x34];
    float height;
    char pad_38[0xd0];
    unsigned char state;
    char pad_109[0x5f];
    int enabled;
    char pad_16c[0xd0];
    Interpolator primary;
    char pad_254[0x88];
    Interpolator secondary;
    char pad_2f4[0x78];
    int timer;
    char pad_370[0x22c];
    struct CallbackObject *object;
};

struct CameraState {
    char pad_00[0x10];
    float origin[3];
    char pad_1c[0x34];
    Interpolator channels[9];
    float factor;
    float scale;
    float duration;
    float values[7];
    unsigned int state;
    float transition;
    unsigned char flags[4];
    float extent[2];
    ObjectCallback saved_callback;
    struct SoundOwner *sound_owner;
    struct SoundObject *sound_object;
    int sound;
    unsigned int counters[3];
    char pad_180[0x18];
    float angle[4];
    char pad_1a8[4];
    float blend;
    char pad_1b0[5];
    unsigned char modes[6];
};

struct CameraTuning {
    float height_step;
    char pad_04[0xc];
    float second_step;
};

extern struct CameraState D_00238F78;
extern const float D_00217E78[3];
extern struct CameraTuning D_001F4948;
extern unsigned int D_001F48D0;
extern unsigned int D_001F48D4;

extern void func_013680(Interpolator *, float, float, float, float);
extern void func_05D128(struct CallbackObject *);
extern void func_061858(struct Player *, unsigned char, unsigned char);
extern void func_0809D0(struct SoundObject *, int, struct Voice **, int, int, int,
                        unsigned char, int, float, float, float, float);
extern void func_07CD28(struct CallbackObject *, unsigned int, float, int, int, float);
extern unsigned int func_12EC98(void);
extern void func_061E68(struct Player *, struct Sound *, int, int, int);
extern void func_062E50(int);

void func_05D5C0(struct Player *player, int play_sound)
{
    struct CameraState *state = &D_00238F78;
    struct SoundObject *sound_object;

    func_013680(&state->channels[0], 0.0f, 0.5f, 0.0f, 100000.0f);
    func_013680(&state->channels[1], 0.0f, D_001F4948.second_step, 0.2f, 100000.0f);
    func_013680(&state->channels[2], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&state->channels[3], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&state->channels[4], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&state->channels[5], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&state->channels[6], 0.0f, 0.3f, 0.2f, 0.10000000894069672f);
    func_013680(&state->channels[7], 0.0f, 0.3f, 0.2f, 0.075f);
    func_013680(&state->channels[8], 0.0f, 0.05f, 0.05f, 100000.0f);

    state->origin[2] = D_00217E78[2];
    state->origin[0] = D_00217E78[0];
    state->origin[1] = D_00217E78[1];
    state->scale = 0.45000001788139343f;
    state->factor = 1.0f;
    state->values[0] = 0.0f;
    state->values[1] = 0.0f;
    state->values[2] = 0.0f;
    state->values[4] = 0.0f;
    state->values[3] = 0.0f;
    state->values[5] = 0.0f;
    state->values[6] = 0.0f;
    state->state = 0;
    state->transition = 0.0f;
    state->flags[0] = 0;
    state->flags[1] = 0;
    state->flags[2] = 0;
    state->extent[0] = 0.0f;
    state->extent[1] = 0.0f;
    if (!state->saved_callback)
        state->saved_callback = player->object->node->callback;
    player->object->node->callback = func_05D128;
    D_001F48D0 = 0;
    D_001F48D4 = 0;
    state->counters[0] = 0;
    state->counters[1] = 0;
    state->counters[2] = 0;
    state->angle[0] = 0.0f;
    state->angle[1] = 0.0f;
    state->angle[2] = 0.0f;
    state->angle[3] = 0.0f;
    state->blend = 0.0f;
    state->modes[0] = 0;
    state->modes[1] = 0;
    state->modes[2] = 0;
    state->modes[3] = 0;
    state->modes[4] = 0;
    state->modes[5] = 0;

    func_013680(&player->primary, 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&player->secondary, player->height, 0.1f, 0.2f, 100000.0f);
    player->primary.current = D_001F4948.height_step;
    player->enabled = 1;
    func_061858(player, player->state, 2);
    sound_object = state->sound_object;
    if (sound_object) {
        func_0809D0(sound_object, state->sound, 0, 0, 0, 0, 0, 1,
                    sound_object->ratios[0], sound_object->ratios[1],
                    sound_object->ratios[2], sound_object->ratios[3]);
    }
    player->timer = 20;
    func_07CD28(player->object, 20, 0.2f, 0, 1, 0.0f);
    if (play_sound) {
        struct SoundSet *set;
        unsigned int category;
        int index;
        state->duration = 150.0f;
        set = state->sound_owner->set;
        category = func_12EC98();
        for (index = 0; index < 8; index++) {
            struct Sound *sound = set->entries[index];
            if (!sound)
                break;
            if (category == set->category[index] || category == 5) {
                func_061E68(player, sound, 0, 1, 1);
                break;
            }
        }
    }
    func_062E50(1);
}
