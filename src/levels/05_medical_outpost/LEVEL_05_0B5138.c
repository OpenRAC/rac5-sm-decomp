/* RAC5 role
 * Symbol: func_0B5138
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_039040 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0B5410.
 * Evidence: D_001EBB80 over D_001EBB78 is the ratio drawn as the progress
 *   bar, D_001EBD30 and D_001EBD38 hold the previously shown pair, and
 *   func_026E30 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B5138; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B5138 */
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

extern Player D_00220E40;
extern Progress *D_001E332C;
extern float D_001EBB78[];
extern float D_001EBB80[];
extern int D_001EBB88[];
extern int D_001EBB90[];
extern int D_001EBB98[];
extern float D_001EBD30[];
extern float D_001EBD38[];

extern Health func_039040(void);
extern LevelEntry *func_026E30(unsigned int index);
extern void func_0B5410(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_001EBB80[slot] = health.current;
    D_001EBB78[slot] = health.maximum;
    entry = func_026E30(D_00220E40.level);
    next = func_026E30(D_00220E40.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_001EBB88[slot] = 0;
        D_001EBB90[slot] = 100;
        D_001EBB98[slot] = 100;
    } else {
        D_001EBB98[slot] = D_001E332C->experience;
        D_001EBB88[slot] = entry->experience;
        D_001EBB90[slot] = next->experience;
    }
    if (D_001EBD30[slot] != health.current || D_001EBD38[slot] != health.maximum) {
        D_001EBB80[slot] = health.current;
        D_001EBD30[slot] = health.current;
        D_001EBB78[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_001EBB78[slot] = maximum;
        D_001EBD38[slot] = maximum;
        func_0B5410();
    }
}

void func_0B5138(int slot)
{
    RefreshSlot(slot, func_039040());
}
