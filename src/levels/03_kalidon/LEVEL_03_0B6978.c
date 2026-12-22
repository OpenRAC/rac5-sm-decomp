/* RAC5 role
 * Symbol: func_0B6978
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_0395F0 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0B6C50.
 * Evidence: D_00214E80 over D_00214E78 is the ratio drawn as the progress
 *   bar, D_00215030 and D_00215038 hold the previously shown pair, and
 *   func_027ED0 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B6978; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B6978 */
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

extern Player D_0024FFC0;
extern Progress *D_0020C62C;
extern float D_00214E78[];
extern float D_00214E80[];
extern int D_00214E88[];
extern int D_00214E90[];
extern int D_00214E98[];
extern float D_00215030[];
extern float D_00215038[];

extern Health func_0395F0(void);
extern LevelEntry *func_027ED0(unsigned int index);
extern void func_0B6C50(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_00214E80[slot] = health.current;
    D_00214E78[slot] = health.maximum;
    entry = func_027ED0(D_0024FFC0.level);
    next = func_027ED0(D_0024FFC0.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_00214E88[slot] = 0;
        D_00214E90[slot] = 100;
        D_00214E98[slot] = 100;
    } else {
        D_00214E98[slot] = D_0020C62C->experience;
        D_00214E88[slot] = entry->experience;
        D_00214E90[slot] = next->experience;
    }
    if (D_00215030[slot] != health.current || D_00215038[slot] != health.maximum) {
        D_00214E80[slot] = health.current;
        D_00215030[slot] = health.current;
        D_00214E78[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_00214E78[slot] = maximum;
        D_00215038[slot] = maximum;
        func_0B6C50();
    }
}

void func_0B6978(int slot)
{
    RefreshSlot(slot, func_0395F0());
}
