/* RAC5 role
 * Symbol: func_0A50E0
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_031000 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0A53B8.
 * Evidence: D_0015BB80 over D_0015BB78 is the ratio drawn as the progress
 *   bar, D_0015BD30 and D_0015BD38 hold the previously shown pair, and
 *   func_0228B0 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A50E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A50E0 */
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

extern Player D_00186D40;
extern Progress *D_0015332C;
extern float D_0015BB78[];
extern float D_0015BB80[];
extern int D_0015BB88[];
extern int D_0015BB90[];
extern int D_0015BB98[];
extern float D_0015BD30[];
extern float D_0015BD38[];

extern Health func_031000(void);
extern LevelEntry *func_0228B0(unsigned int index);
extern void func_0A53B8(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_0015BB80[slot] = health.current;
    D_0015BB78[slot] = health.maximum;
    entry = func_0228B0(D_00186D40.level);
    next = func_0228B0(D_00186D40.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_0015BB88[slot] = 0;
        D_0015BB90[slot] = 100;
        D_0015BB98[slot] = 100;
    } else {
        D_0015BB98[slot] = D_0015332C->experience;
        D_0015BB88[slot] = entry->experience;
        D_0015BB90[slot] = next->experience;
    }
    if (D_0015BD30[slot] != health.current || D_0015BD38[slot] != health.maximum) {
        D_0015BB80[slot] = health.current;
        D_0015BD30[slot] = health.current;
        D_0015BB78[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_0015BB78[slot] = maximum;
        D_0015BD38[slot] = maximum;
        func_0A53B8();
    }
}

void func_0A50E0(int slot)
{
    RefreshSlot(slot, func_031000());
}
