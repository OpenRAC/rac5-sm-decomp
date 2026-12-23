/* RAC5 role
 * Symbol: func_18B008
 * Name: Level01OceanSound::update
 * Kind: descriptive
 * Subsystem: Audio / Ambient sound
 * Confidence: high
 * Behavior: Per-frame update of the ocean sound. After a start delay it
 *   tests whether the player is inside one of four volumes and outside four
 *   others, and passes the answer to func_18B468 or func_18B268, which start
 *   or stop the sound. While fading in or out it changes the level by a
 *   thirtieth per frame; at zero the sound is stopped with func_18B218 and at
 *   one the phase becomes 3. It then sets the volume of the voice from the
 *   sound volume and the level, halved in one global mode.
 * Evidence: The class name comes from the callback table. func_084D08 is the
 *   accepted point-in-volume test, and D_0023E540 is the player record with
 *   its position at 0x30. func_18B218 stops the positional sound of the
 *   object. The meaning of the mode word D_00223780 and of the player kinds
 *   tested by func_0373E8 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x18B008; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x18B008 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Volume Volume;

typedef struct {
    Volume *inside[4];
    Volume *outside[4];
} Setup;

typedef struct {
    char pad_00[0x14];
    float volume;
} Sound;

typedef struct {
    float level;
    Sound *sound;
    Sound *alternate;
    Sound *voice;
} State;

typedef struct {
    char pad_00[0x45];
    unsigned char phase;
    char pad_46[0xE];
    Setup *setup;
    State *state;
    char pad_5C[0x14];
    float delay;
} OceanSound;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Player;

extern int D_00223780;
extern Player D_0023E540;

extern int func_0373E8(Player *player);
extern int func_084D08(const Volume *volume, const Vec3 *point);
extern void func_18B218(OceanSound *object);
extern void func_18B268(OceanSound *object, int wanted);
extern void func_18B468(OceanSound *object, int wanted);

static __inline__ Player *GetPlayer(void)
{
    return &D_0023E540;
}

static __inline__ int IsAtSea(const Setup *setup, const Vec3 *point)
{
    int at_sea = 0;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 4; i++) {
        if (setup->inside[i] != 0 && func_084D08(setup->inside[i], point)) {
            at_sea = 1;
            break;
        }
    }
    if (at_sea) {
        for (j = 0; j < 4; j++) {
            if (setup->outside[j] != 0 && func_084D08(setup->outside[j], point)) {
                at_sea = 0;
                break;
            }
        }
    }
    return at_sea;
}

void func_18B008(OceanSound *object)
{
    Setup *setup;
    State *state;
    int wanted;
    float volume;

    if (object->delay > 0.0f) {
        object->delay -= 1.0f;
        return;
    }

    setup = object->setup;
    state = object->state;
    wanted = IsAtSea(setup, &GetPlayer()->position);
    if (state->alternate != 0 && !(func_0373E8(&D_0023E540) & 0xFF))
        func_18B468(object, wanted);
    else
        func_18B268(object, wanted);

    if (object->phase == 1 || object->phase == 2) {
        if (object->phase == 1) {
            state->level += 0.033333335f;
            if (state->level >= 1.0f) {
                state->level = 1.0f;
                object->phase = 3;
            }
        } else {
            state->level -= 0.033333335f;
            if (state->level <= 0.0f) {
                func_18B218(object);
                return;
            }
        }
    }

    volume = state->sound->volume * state->level;
    if (D_00223780 == 1)
        volume *= 0.5f;
    if (state->voice != 0)
        state->voice->volume = volume;
}
