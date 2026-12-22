/* RAC5 role
 * Symbol: func_0BD4A0
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_0402A8 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0BD778.
 * Evidence: D_002117C0 over D_002117B8 is the ratio drawn as the progress
 *   bar, D_00211970 and D_00211978 hold the previously shown pair, and
 *   func_0287D8 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BD4A0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BD4A0 */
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

extern Player D_0024C650;
extern Progress *D_00208C2C;
extern float D_002117B8[];
extern float D_002117C0[];
extern int D_002117C8[];
extern int D_002117D0[];
extern int D_002117D8[];
extern float D_00211970[];
extern float D_00211978[];

extern Health func_0402A8(void);
extern LevelEntry *func_0287D8(unsigned int index);
extern void func_0BD778(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_002117C0[slot] = health.current;
    D_002117B8[slot] = health.maximum;
    entry = func_0287D8(D_0024C650.level);
    next = func_0287D8(D_0024C650.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_002117C8[slot] = 0;
        D_002117D0[slot] = 100;
        D_002117D8[slot] = 100;
    } else {
        D_002117D8[slot] = D_00208C2C->experience;
        D_002117C8[slot] = entry->experience;
        D_002117D0[slot] = next->experience;
    }
    if (D_00211970[slot] != health.current || D_00211978[slot] != health.maximum) {
        D_002117C0[slot] = health.current;
        D_00211970[slot] = health.current;
        D_002117B8[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_002117B8[slot] = maximum;
        D_00211978[slot] = maximum;
        func_0BD778();
    }
}

void func_0BD4A0(int slot)
{
    RefreshSlot(slot, func_0402A8());
}
