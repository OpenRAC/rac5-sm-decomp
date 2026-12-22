/* RAC5 role
 * Symbol: func_0970A0
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_02EDE0 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_097378.
 * Evidence: D_00151480 over D_00151478 is the ratio drawn as the progress
 *   bar, D_00151630 and D_00151638 hold the previously shown pair, and
 *   func_021ED0 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0970A0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0970A0 */
typedef struct {
    float current;
    float maximum;
} Health;

typedef struct {
    int unknown;
    int experience;
} LevelEntry;

typedef struct {
    char pad00[0xFC8];
    int level;
} Player;

typedef struct {
    char pad00[0x1C74];
    int experience;
} Progress;

extern Player D_0017D2C0;
extern Progress *D_00148C2C;
extern float D_00151478[];
extern float D_00151480[];
extern int D_00151488[];
extern int D_00151490[];
extern int D_00151498[];
extern float D_00151630[];
extern float D_00151638[];

extern Health func_02EDE0(void);
extern LevelEntry *func_021ED0(unsigned int index);
extern void func_097378(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_00151480[slot] = health.current;
    D_00151478[slot] = health.maximum;
    entry = func_021ED0(D_0017D2C0.level);
    next = func_021ED0(D_0017D2C0.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_00151488[slot] = 0;
        D_00151490[slot] = 100;
        D_00151498[slot] = 100;
    } else {
        D_00151498[slot] = D_00148C2C->experience;
        D_00151488[slot] = entry->experience;
        D_00151490[slot] = next->experience;
    }
    if (D_00151630[slot] != health.current || D_00151638[slot] != health.maximum) {
        D_00151480[slot] = health.current;
        D_00151630[slot] = health.current;
        D_00151478[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_00151478[slot] = maximum;
        D_00151638[slot] = maximum;
        func_097378();
    }
}

void func_0970A0(int slot)
{
    RefreshSlot(slot, func_02EDE0());
}
