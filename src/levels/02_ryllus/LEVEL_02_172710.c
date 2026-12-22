/* RAC5 role
 * Symbol: func_172710
 * Name: CrankedObject_Update
 * Kind: descriptive
 * Subsystem: Moby classes / Cranked object
 * Confidence: high
 * Behavior: Update of the CrankedObject class. In its rest state it waits
 *   until its crank is used. While the crank turns, the object height follows
 *   the turn of the crank; at the full turn it stays there. When the crank is
 *   released early it sinks back on a spring and plays an effect at the end.
 *   It starts and stops the matching sounds and refreshes its bounds in the
 *   collision grid.
 * Evidence: func_172E28 looks for a user of the two cranks, func_040C50
 *   returns the turn of the user, D_00235E90 holds the definition with the
 *   raised height and the spring, func_0872A0 and func_087408 start and stop
 *   sounds and func_09BC40 files the bounds. The class callback table names
 *   CrankedObject::update for this address.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x172710; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x172710 */
typedef struct Object Object;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x1C];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Sound {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float near_1C;
    float far_20;
} Sound;

typedef struct Voice {
    char pad_00[0x14];
    float volume_14;
} Voice;

typedef struct Config {
    unsigned int primary_00;
    float height_04;
    float step_08;
    float velocity_0C;
    Sound *sounds_10[3];
    Voice *turn_voice_1C;
    unsigned int secondary_20;
} Config;

typedef struct Link {
    struct Link *next_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char region_0F;
    Object *owner_10;
    struct Link *previous_14;
} Link;

typedef struct State {
    void *user_00;
    Link link_04;
    Voice *return_voice_1C;
} State;

struct Object {
    char pad_00[0x30];
    Vec4 position_30;
    Class *class_40;
    unsigned char variant_44;
    unsigned char mode_45;
    unsigned char definition_46;
    char pad_47[0xD];
    Config *config_54;
    State *state_58;
    int instance_id_5C;
    char pad_60[4];
    unsigned int flags_64;
};

typedef struct Spring {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct Definition {
    unsigned int variant_id_00;
    float return_step_04;
    float raised_y_08;
    Spring spring_0C;
    unsigned char only_unraised_18;
    char pad_19[3];
    unsigned int alternate_sound_1C;
    unsigned int primary_sound_20;
    unsigned int stop_sound_24;
    float effect_size_28;
    float effect_first_2C;
    float effect_second_30;
    unsigned int region_flags_34;
    char *effect_38;
} Definition;

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern float D_00203F1C;
extern void *D_0021C5FC;
extern const Definition D_00235E90[];
extern Grid D_00246BF8[];

extern unsigned char SND_IsLooping__FPC9GDE_Sound(const Sound *sound);
extern float func_040C50(void *user);
extern void func_082F58(Object *object, int notify);
extern void func_0872A0(Object *object, Sound *sound, Voice **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern void func_087408(Voice *voice);
extern int func_088610(void *low, void *high, void *object);
extern void func_09BC40(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_1104E8(void *emitter, Object *object, float size, float a, float b, char *definition, int blend);
extern int func_172E28(Object *object);

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return (object->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->class_40->kind_3F == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void RemoveLink(Link *link)
{
    if (link->previous_14) {
        link->previous_14->next_00 = link->next_00;
        if (link->next_00)
            link->next_00->previous_14 = link->previous_14;
        link->previous_14 = 0;
    }
}

static inline void FileLink(Link *link, Vec4 *low, Vec4 *high, int wide, unsigned int flags)
{
    RemoveLink(link);
    link->region_0F = wide;
    func_09BC40(&D_00246BF8[wide], link, low, high, flags);
}

static inline void MoveLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_088610(&low, &high, link->owner_10))
        FileLink(link, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    else
        RemoveLink(link);
}

static inline const int *Min(const int *a, const int *b)
{
    return (*a < *b) ? a : b;
}

static inline void StepSpring(float *position, float *velocity, float target, const Spring *spring)
{
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;
    int most = 2;
    int wanted = (int)(D_00203F1C * 59.998802f);
    int steps = *Min(&wanted, &most);

    if (steps > 0) {
        do {
            *velocity = (target - *position) * stiffness - *velocity * damping;
            if (*velocity > limit) {
                *velocity = limit;
            } else if (*velocity < -limit) {
                *velocity = -limit;
            }
            *position += *velocity;
        } while (--steps != 0);
    }
}

static inline void PlaySound(Object *object, Sound *sound, Voice **voice)
{
    if (sound)
        func_0872A0(object, sound, voice, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->near_1C, sound->far_20);
}

static inline void StopVoice(Voice **voice)
{
    if (*voice) {
        func_087408(*voice);
        *voice = 0;
    }
}

static inline void SetVolume(Voice *voice, float volume)
{
    if (voice)
        voice->volume_14 = volume;
}

void func_172710(Object *object)
{
    Config *config = object->config_54;
    State *state = object->state_58;

    switch (object->mode_45) {
    case 0:
        if (func_172E28(object)) {
            config->height_04 = 0.0f;
            object->mode_45 = 2;
            if (config->sounds_10[1]) {
                PlaySound(object, config->sounds_10[1], &config->turn_voice_1C);
                SetVolume(config->turn_voice_1C, 0.0f);
            }
        }
        break;
    case 1: {
        const Definition *definition = &D_00235E90[object->definition_46];
        float step;

        StepSpring(&config->step_08, &config->velocity_0C, definition->return_step_04, &definition->spring_0C);
        step = config->step_08;
        config->height_04 += step;
        if ((definition->raised_y_08 < 0.0f && config->height_04 >= 0.0f) || (definition->raised_y_08 > 0.0f && config->height_04 <= 0.0f)) {
            step -= config->height_04;
            object->mode_45 = 0;
            func_087408(state->return_voice_1C);
            if (definition->effect_38)
                func_1104E8(D_0021C5FC, object, definition->effect_size_28, definition->effect_first_2C, definition->effect_second_30, definition->effect_38, 0);
        }
        object->position_30.y += step;
        MoveLink(&state->link_04, GetRegionFlags(object) | D_00235E90[object->definition_46].region_flags_34);
        break;
    }
    case 2: {
        float turn;
        float height;

        if (!func_172E28(object)) {
            StopVoice(&config->turn_voice_1C);
            object->mode_45 = 1;
            if (config->sounds_10[2]) {
                if (SND_IsLooping__FPC9GDE_Sound(config->sounds_10[2]))
                    PlaySound(object, config->sounds_10[2], &state->return_voice_1C);
                else
                    PlaySound(object, config->sounds_10[2], 0);
            }
            break;
        }
        if (state->user_00)
            turn = func_040C50(state->user_00);
        else
            turn = 1.0f;
        if (turn == 1.0f) {
            StopVoice(&config->turn_voice_1C);
            PlaySound(object, config->sounds_10[0], 0);
            object->mode_45 = 3;
            if (D_00235E90[object->definition_46].only_unraised_18) {
                func_082F58(object, 1);
                break;
            }
        }
        height = turn * D_00235E90[object->definition_46].raised_y_08;
        if (height == config->height_04) {
            SetVolume(config->turn_voice_1C, 0.0f);
        } else {
            object->position_30.y += height - config->height_04;
            config->height_04 = height;
            SetVolume(config->turn_voice_1C, 1.0f);
        }
        MoveLink(&state->link_04, GetRegionFlags(object) | D_00235E90[object->definition_46].region_flags_34);
        break;
    }
    }
}
