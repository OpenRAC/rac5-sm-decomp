/* RAC5 role
 * Symbol: func_026B88
 * Name: InitPlayerOptions
 * Kind: descriptive
 * Subsystem: Player / Options
 * Confidence: medium
 * Behavior: Stores the pointer to the player state in a global. When the state
 *   was not set up before, or when the second argument asks for a reset, it
 *   marks the state as set up, clears one field and gives both player records
 *   their defaults: a sound volume of 255, a music volume of 150, scale values
 *   of 1, -1, 1 and 1, mode 2 and a name made from the player number that is
 *   copied to two name fields.
 * Evidence: func_026978 returns whether the first byte of the state is set.
 *   The default name comes from sprintf with the format at D_00215BF0 and is
 *   copied with strncpy, 7 characters each. LEVEL_16:0x0263F0 copies the words
 *   at 0x48 and 0x4C of the state, and 0x5F8 further for the second player, to
 *   0x18 and 0x1C of the settings, which hold the volumes of music and sound.
 *   The names of the other numeric options are guesses from their values.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x026B88; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x026B88 */
typedef struct {
    char name[17];
    char display_name[17];
    char pad_22[6];
    float scale;
    float sign;
    float gain;
    float weight;
    char pad_38[4];
    int flags;
    char pad_40[4];
    int music_volume;
    int sound_volume;
    char pad_4C[4];
    int mode;
    char pad_54[0x5A4];
} PlayerOptions;

typedef struct {
    unsigned char initialized;
    PlayerOptions players[2];
    char pad_BF4[0x8C];
    int field_C80;
} PlayerState;

typedef struct {
    PlayerState *state;
} PlayerStateRef;

extern PlayerStateRef D_001FCFB0;
extern const char D_00215BF0[];

extern int func_026978(void);
extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *d, const char *s, unsigned int n);

void func_026B88(PlayerState *state, int reset)
{
    char name[64];
    int i;

    D_001FCFB0.state = state;
    if (!func_026978() || reset) {
        D_001FCFB0.state->initialized = 1;
        D_001FCFB0.state->field_C80 = 0;
        for (i = 0; i < 2; i++) {
            D_001FCFB0.state->players[i].sound_volume = 255;
            D_001FCFB0.state->players[i].music_volume = 150;
            D_001FCFB0.state->players[i].flags = 0;
            D_001FCFB0.state->players[i].scale = 1.0f;
            D_001FCFB0.state->players[i].sign = -1.0f;
            D_001FCFB0.state->players[i].gain = 1.0f;
            D_001FCFB0.state->players[i].weight = 1.0f;
            D_001FCFB0.state->players[i].mode = 2;
            sprintf(name, D_00215BF0, i);
            strncpy(D_001FCFB0.state->players[i].name, name, 7);
            strncpy(D_001FCFB0.state->players[i].display_name, name, 7);
        }
    }
}
