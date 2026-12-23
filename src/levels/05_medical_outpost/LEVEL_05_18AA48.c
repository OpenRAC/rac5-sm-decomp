/* RAC5 role
 * Symbol: func_18AA48
 * Name: StartPortalState
 * Kind: descriptive
 * Subsystem: Level objects / Teleporter
 * Confidence: medium
 * Behavior: Puts a teleporter pad into the state given by the caller. It
 *   sets the clock of the pad to zero, clears one status flag, sets a counter
 *   in the pad data to 25 and plays the sound of the pad when one is loaded.
 * Evidence: The initializer of the Lvl05Portal class hands this function to
 *   a registration call as the callback of the linked object, and the update
 *   function of the same class reads the state and the clock at the same
 *   offsets. func_07E070 plays a sound at an object with the ranges of the
 *   sound record D_001F78CC. The meaning of the flag and of the value 25 is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18AA48; one complete USA placement
 */

/* LEVEL_05.REL:0x18AA48 */
typedef struct {
    char pad_00[0x60];
    int segment;
} PadData;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x12];
    PadData *data;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float time;
} Pad;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

extern struct {
    Sound *sound;
} D_001F78CC;

extern void func_07E070(Pad *object, Sound *sound, void **voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch, float near, float far);

static __inline__ void PlaySound(Pad *object, Sound *sound, void **voice)
{
    if (sound != 0)
        func_07E070(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_18AA48(Pad *pad, unsigned char state)
{
    pad->state = state;
    pad->flags &= ~0x10;
    pad->time = 0.0f;
    pad->data->segment = 25;
    PlaySound(pad, D_001F78CC.sound, 0);
}
