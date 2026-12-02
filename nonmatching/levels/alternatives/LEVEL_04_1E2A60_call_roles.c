/* USA LEVEL_04.REL:0x1E2A60, 304-byte sound and effect initializer.
 * The gnu-ee-trial-divpad-blockmove profile links LEVEL_04 exactly. At
 * LEVEL_08.REL:0x20A038 the first strict difference is +0x2C (eight words
 * differ). The current call proof covers the two callees. Reopen when the
 * gate can also verify the asset slots at offsets +4 and +8 from their
 * independently accepted producer's table.
 */
typedef struct Voice Voice;

typedef struct {
    char pad_00[0x14];
    float param_14;
    float param_18;
    float param_1C;
    float param_20;
} Sound;

typedef struct {
    char pad_00[0x40];
    unsigned int flags_40;
} LinkOwner;

typedef struct {
    char pad_00[0x10];
    LinkOwner *owner_10;
} Link;

typedef struct {
    char pad_00[0x40];
    Link *link_40;
} Actor;

typedef struct {
    float values[6];
} EffectParams;

typedef struct {
    char pad_00[0x88];
    Voice *voice_88;
    char pad_8C[8];
    EffectParams params_94;
    char pad_AC[4];
    EffectParams params_B0;
    char pad_C8[4];
    int w_CC;
    unsigned char b_D0;
} State;

extern Sound *D_003B3DF4;
extern Sound *D_003B3DF8;
extern void func_083E30(Actor *actor, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char prio, int b0,
                        float pitch, float volume, float inner, float outer);
extern void func_0F0498(EffectParams *p, float a, float b, float c, float d);

static __inline__ void Play(Actor *actor, Sound *sound, Voice **handle)
{
    if (sound != 0) {
        func_083E30(actor, (int)sound, handle, 0, 0, 0, 0, 1,
                    sound->param_14, sound->param_18, sound->param_1C, sound->param_20);
    }
}

void func_1E2A60(State *state, Actor *actor, const float *position, void *params)
{
    if (actor->link_40->owner_10->flags_40 & 1) {
        Play(actor, D_003B3DF4, &state->voice_88);
    } else {
        Play(actor, D_003B3DF8, &state->voice_88);
    }
    state->w_CC = 0;
    state->b_D0 = 1;
    func_0F0498(&state->params_B0, 0.41887906193733215f, 0.1f, 0.2f, 0.41887906193733215f);
    func_0F0498(&state->params_94, -0.20943953096866608f, 0.05f, 0.1f, 0.10471976548433304f);
}
