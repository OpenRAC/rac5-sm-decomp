/* RAC5 role
 * Symbol: func_0B7E10
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_039AE8 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0B80E8.
 * Evidence: D_00205800 over D_002057F8 is the ratio drawn as the progress
 *   bar, D_002059B0 and D_002059B8 hold the previously shown pair, and
 *   func_0278D0 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B7E10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B7E10 */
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

extern Player D_0023E540;
extern Progress *D_001FCFAC;
extern float D_002057F8[];
extern float D_00205800[];
extern int D_00205808[];
extern int D_00205810[];
extern int D_00205818[];
extern float D_002059B0[];
extern float D_002059B8[];

extern Health func_039AE8(void);
extern LevelEntry *func_0278D0(unsigned int index);
extern void func_0B80E8(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_00205800[slot] = health.current;
    D_002057F8[slot] = health.maximum;
    entry = func_0278D0(D_0023E540.level);
    next = func_0278D0(D_0023E540.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_00205808[slot] = 0;
        D_00205810[slot] = 100;
        D_00205818[slot] = 100;
    } else {
        D_00205818[slot] = D_001FCFAC->experience;
        D_00205808[slot] = entry->experience;
        D_00205810[slot] = next->experience;
    }
    if (D_002059B0[slot] != health.current || D_002059B8[slot] != health.maximum) {
        D_00205800[slot] = health.current;
        D_002059B0[slot] = health.current;
        D_002057F8[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_002057F8[slot] = maximum;
        D_002059B8[slot] = maximum;
        func_0B80E8();
    }
}

void func_0B7E10(int slot)
{
    RefreshSlot(slot, func_039AE8());
}
