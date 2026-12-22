/* RAC5 role
 * Symbol: func_0F1418
 * Name: LoadProfileOptions
 * Kind: inferred
 * Subsystem: Multiplayer / Profile menu
 * Confidence: medium
 * Behavior: Prepares the option part of the game state for the selected
 *   profile. It clears two words, sets three words to 1, sets three floats to
 *   -1, 1 and 1, and then copies one float and five words of the current
 *   0x5F8-byte profile into the state. Returns nothing.
 * Evidence: D_00104194 is the state record, D_00104198 the profile table and
 *   the index comes from offset 0x174 of the record in D_00137A28. A neighbour
 *   copies the same fields in the other direction, from the state into a
 *   profile. The meaning of the single options is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F1418; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F1418 */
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
} D_00104194;
extern struct {
    Settings *value;
} D_00137A28;
extern struct {
    Profile *value;
} D_00104198;

static __inline__ Profile *GetProfile(void)
{
    return &D_00104198.value[D_00137A28.value->profile];
}

void func_0F1418(void)
{
    D_00104194.value->field08 = 0;
    D_00104194.value->field0C = 0;
    D_00104194.value->field14 = 1;
    D_00104194.value->field10 = 1;
    D_00104194.value->scale2C = -1.0f;
    D_00104194.value->scale30 = 1.0f;
    D_00104194.value->scale34 = 1.0f;
    D_00104194.value->field38 = 1;
    D_00104194.value->option28 = GetProfile()->option28;
    D_00104194.value->option24 = GetProfile()->option24;
    D_00104194.value->option40 = GetProfile()->option40;
    D_00104194.value->option18 = GetProfile()->option18;
    D_00104194.value->option1C = GetProfile()->option1C;
    D_00104194.value->option44 = GetProfile()->option44;
}
