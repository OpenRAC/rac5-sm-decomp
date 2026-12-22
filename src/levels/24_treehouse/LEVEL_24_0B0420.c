/* RAC5 role
 * Symbol: func_0B0420
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_0344A8 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0B06F8.
 * Evidence: D_001CD480 over D_001CD478 is the ratio drawn as the progress
 *   bar, D_001CD630 and D_001CD638 hold the previously shown pair, and
 *   func_025850 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B0420; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B0420 */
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

extern Player D_00201040;
extern Progress *D_001C4C2C;
extern float D_001CD478[];
extern float D_001CD480[];
extern int D_001CD488[];
extern int D_001CD490[];
extern int D_001CD498[];
extern float D_001CD630[];
extern float D_001CD638[];

extern Health func_0344A8(void);
extern LevelEntry *func_025850(unsigned int index);
extern void func_0B06F8(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_001CD480[slot] = health.current;
    D_001CD478[slot] = health.maximum;
    entry = func_025850(D_00201040.level);
    next = func_025850(D_00201040.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_001CD488[slot] = 0;
        D_001CD490[slot] = 100;
        D_001CD498[slot] = 100;
    } else {
        D_001CD498[slot] = D_001C4C2C->experience;
        D_001CD488[slot] = entry->experience;
        D_001CD490[slot] = next->experience;
    }
    if (D_001CD630[slot] != health.current || D_001CD638[slot] != health.maximum) {
        D_001CD480[slot] = health.current;
        D_001CD630[slot] = health.current;
        D_001CD478[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_001CD478[slot] = maximum;
        D_001CD638[slot] = maximum;
        func_0B06F8();
    }
}

void func_0B0420(int slot)
{
    RefreshSlot(slot, func_0344A8());
}
