/* RAC5 role
 * Symbol: func_11F318
 * Name: LoadProfileOptions
 * Kind: inferred
 * Subsystem: Multiplayer / Profile menu
 * Confidence: medium
 * Behavior: Prepares the option part of the game state for the selected
 *   profile. It clears two words, sets three words to 1, sets three floats to
 *   -1, 1 and 1, and then copies one float and five words of the current
 *   0x5F8-byte profile into the state. Returns nothing.
 * Evidence: D_001A1AB4 is the state record, D_001A1AB8 the profile table and
 *   the index comes from offset 0x174 of the record in D_001E00A8. A neighbour
 *   copies the same fields in the other direction, from the state into a
 *   profile. The meaning of the single options is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x11F318; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x11F318 */
typedef struct {
    char pad00[8];
    int field08;
    int field0C;
    int field10;
    int field14;
    int option18;
    int option1C;
    char pad20[4];
    int option24;
    float option28;
    float scale2C;
    float scale30;
    float scale34;
    int field38;
    char pad3C[4];
    int option40;
    int option44;
} State;

typedef struct {
    char pad00[0x2C];
    float option28;
    char pad30[0x10];
    int option24;
    int option40;
    int option18;
    int option1C;
    int option44;
    char pad54[0x5F8 - 0x54];
} Profile;

typedef struct {
    char pad000[0x174];
    int profile;
} Settings;

extern struct {
    State *value;
} D_001A1AB4;
extern struct {
    Settings *value;
} D_001E00A8;
extern struct {
    Profile *value;
} D_001A1AB8;

static __inline__ Profile *GetProfile(void)
{
    return &D_001A1AB8.value[D_001E00A8.value->profile];
}

void func_11F318(void)
{
    D_001A1AB4.value->field08 = 0;
    D_001A1AB4.value->field0C = 0;
    D_001A1AB4.value->field14 = 1;
    D_001A1AB4.value->field10 = 1;
    D_001A1AB4.value->scale2C = -1.0f;
    D_001A1AB4.value->scale30 = 1.0f;
    D_001A1AB4.value->scale34 = 1.0f;
    D_001A1AB4.value->field38 = 1;
    D_001A1AB4.value->option28 = GetProfile()->option28;
    D_001A1AB4.value->option24 = GetProfile()->option24;
    D_001A1AB4.value->option40 = GetProfile()->option40;
    D_001A1AB4.value->option18 = GetProfile()->option18;
    D_001A1AB4.value->option1C = GetProfile()->option1C;
    D_001A1AB4.value->option44 = GetProfile()->option44;
}
