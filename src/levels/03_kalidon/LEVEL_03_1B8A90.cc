/* RAC5 role
 * Symbol: func_1B8A90
 * Name: ActivateShieldCharger
 * Kind: descriptive
 * Subsystem: Moby classes / Shield charger
 * Confidence: high
 * Behavior: Activation of a ShieldCharger. When the gadget has no charge
 *   left it shows a help text and returns 0. Otherwise it takes one charge,
 *   clears the state, starts four effect groups and gives each of them six
 *   random angles, sets level, full charge and color, moves the object to the
 *   hero and plays two sounds. For the ripple surface it fills a table of 256
 *   colors that fades from a pale tone to blue, finds the lowest and the
 *   highest point of the surface and clears the two height arrays. It returns
 *   1.
 * Evidence: The class callback table names ShieldCharger::activate for this
 *   address. The state fields match LEVEL_01_1A7A48 and LEVEL_01_1A7780,
 *   func_0244F8 returns the record of gadget 7, func_1BB498 finds the surface
 *   point nearest to a position and D_00221BCC and D_00221BD0 are the points
 *   that LEVEL_01_1A9E70 starts ripples from. The color table D_003B23A8 is
 *   read by LEVEL_01_1A9480.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1B8A90; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1B8A90 */
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Color {
    float red;
    float green;
    float blue;
    float alpha;
};

struct Effect {
    float period;
};

struct EffectGroup {
    char pad_00[0x28];
};

struct Resource {
    char pad_00[4];
    int type;
};

struct Variant {
    char pad_00[4];
    Resource *resource;
    char pad_08[0x2C];
};

struct Model {
    char pad_00[4];
    Variant *variants;
};

struct State {
    int owner_0000;
    EffectGroup groups_0004[4];
    float angles_00A4[6][4];
    int wave_count_0104;
    int waves_0108[0x1EC];
    int waves_08B8[0x1EC];
    float zap_delay_1068;
    unsigned int color_106C;
    float charge_1070;
    float blink_time_1074;
    int level_1078;
    int voice_107C;
    int sound_delay_1080;
};

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    unsigned char variant;
    unsigned char mode;
    char pad_46[0x12];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[4];
    unsigned int color;
    float age;
};

struct Player {
    char pad_00[0xF8];
    int gadget_bank;
};

struct Gadget {
    char pad_00[0x3C];
    int level;
    int count;
};

struct Hero {
    char pad_00[0x30];
    Vec3 position;
};

struct Music {
    char pad_00[0xD];
    unsigned char volume;
};

struct Sound {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_range;
    float far_range;
};

extern "C" {
extern struct {
    Player *player;
} D_0020CC64;
extern int D_00221BCC;
extern int D_00221BD0;
extern int D_00221BDC;
extern Effect D_00221BE0;
extern struct {
    unsigned int color;
} D_00221C08;
extern int D_002336F0;
extern char D_00241DA0[];
extern const float D_00241E48[];
extern Music D_0024BDB0;
extern Hero D_0024FFC0;
extern Color D_003B23A8[256];
extern struct {
    Sound *sound;
} D_003B33AC;
extern struct {
    Sound *sound;
} D_003B33B0;

extern void *memset(void *dst, int value, unsigned int size);
extern int rand(void);
extern Gadget *func_0244F8(int gadget, int bank);
extern void func_0807B0(Object *object, Sound *sound, int *voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_range, float far_range);
extern int func_0B3A20(char *line, int index, unsigned int flags);
extern void func_0EBA40(EffectGroup *group, int count, Effect *effect);
extern unsigned int func_1BB498(Object *object, Vec4 point);
}

#define SHOW_TEXT(voice, text) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 24 of 359 words differ */ \
        func_0B3A20(voice, text, 0xFFFFFFFF); \
    } while (0)

static inline float RandomFloat(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656613e-10f * range + low;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void CopyPosition(Object *object, const Hero *hero)
{
    Copy(&object->position, &hero->position);
}

static inline void PlaySound(Object *object, Sound *sound, int *voice)
{
    if (sound)
        func_0807B0(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_range, sound->far_range);
}

static inline void RestoreMusic(void)
{
    if (D_002336F0 == 9 && (unsigned int)(D_0024BDB0.volume - 1) < 0x3F)
        D_0024BDB0.volume = 0x80;
}

static inline Resource *GetResource(Object *object)
{
    return object->model->variants[object->variant].resource;
}

static inline void SetPart(float *part, unsigned int value)
{
    *part = (float)((value << 1) >> 1);
}

static inline void SetColor(Color *color, unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
{
    SetPart(&color->red, red);
    SetPart(&color->green, green);
    SetPart(&color->blue, blue);
    SetPart(&color->alpha, alpha);
}

extern "C" int func_1B8A90(Object *object)
{
    RestoreMusic();

    State *state = object->state;

    state->owner_0000 = 0;
    state->sound_delay_1080 = 0;

    Gadget *gadget = func_0244F8(7, D_0020CC64.player->gadget_bank);

    if (gadget->count == 0) {
        SHOW_TEXT(D_00241DA0, -60);
        return 0;
    }
    memset(state->groups_0004, 0, sizeof(state->groups_0004));
    EffectGroup *group = state->groups_0004;
    for (unsigned int i = 0; i < 4; i++, group++) {
        func_0EBA40(group, D_00221BDC, &D_00221BE0);
        state->angles_00A4[0][i] = RandomFloat(0.0f, 3.1415927f);
        state->angles_00A4[1][i] = RandomFloat(0.0f, 3.1415927f);
        state->angles_00A4[2][i] = RandomFloat(0.0f, 3.1415927f);
        state->angles_00A4[3][i] = RandomFloat(0.0f, 3.1415927f);
        state->angles_00A4[4][i] = RandomFloat(0.0f, 3.1415927f);
        state->angles_00A4[5][i] = RandomFloat(0.0f, 3.1415927f);
    }
    int level = gadget->level;

    state->level_1078 = level;
    state->charge_1070 = D_00241E48[level];
    state->color_106C = D_00221C08.color;
    state->blink_time_1074 = 0.0f;
    state->zap_delay_1068 = 0.0f;
    object->color = state->color_106C;
    object->flags |= 0x20;
    object->age = 0.0f;
    object->mode = 0;
    gadget->count--;
    CopyPosition(object, &D_0024FFC0);
    PlaySound(object, D_003B33AC.sound, &state->voice_107C);
    PlaySound(object, D_003B33B0.sound, 0);
    if (GetResource(object)->type == 0x10000006) {
        for (unsigned int i = 0; i < 256; i++) {
            unsigned int fade = i << 2;
            if (fade > 255)
                fade = 255;
            unsigned int shade = i >> 1;
            if (shade > 128)
                shade = 128;

            unsigned int red = 255 - fade;
            unsigned int green = 192 - shade;
            unsigned int blue = 255;
            unsigned int alpha = 127;

            SetColor(&D_003B23A8[i], red, green, blue, alpha);
        }

        Vec4 down = { 0.0f, -1.0f, 0.0f, 0.0f };
        D_00221BCC = func_1BB498(object, down);

        Vec4 up = { 0.0f, 1.0f, 0.0f, 0.0f };
        D_00221BD0 = func_1BB498(object, up);

        memset(state->waves_0108, 0, sizeof(state->waves_0108));
        memset(state->waves_08B8, 0, sizeof(state->waves_08B8));
        state->wave_count_0104 = 0;
    }
    return 1;
}
