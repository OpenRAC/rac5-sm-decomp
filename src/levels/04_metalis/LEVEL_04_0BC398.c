/* RAC5 role
 * Symbol: func_0BC398
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_03CE40 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0BC670.
 * Evidence: D_00215CC0 over D_00215CB8 is the ratio drawn as the progress
 *   bar, D_00215E70 and D_00215E78 hold the previously shown pair, and
 *   func_027C80 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0BC398; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0BC398 */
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

extern Player D_0024F950;
extern Progress *D_0020D12C;
extern float D_00215CB8[];
extern float D_00215CC0[];
extern int D_00215CC8[];
extern int D_00215CD0[];
extern int D_00215CD8[];
extern float D_00215E70[];
extern float D_00215E78[];

extern Health func_03CE40(void);
extern LevelEntry *func_027C80(unsigned int index);
extern void func_0BC670(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_00215CC0[slot] = health.current;
    D_00215CB8[slot] = health.maximum;
    entry = func_027C80(D_0024F950.level);
    next = func_027C80(D_0024F950.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_00215CC8[slot] = 0;
        D_00215CD0[slot] = 100;
        D_00215CD8[slot] = 100;
    } else {
        D_00215CD8[slot] = D_0020D12C->experience;
        D_00215CC8[slot] = entry->experience;
        D_00215CD0[slot] = next->experience;
    }
    if (D_00215E70[slot] != health.current || D_00215E78[slot] != health.maximum) {
        D_00215CC0[slot] = health.current;
        D_00215E70[slot] = health.current;
        D_00215CB8[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_00215CB8[slot] = maximum;
        D_00215E78[slot] = maximum;
        func_0BC670();
    }
}

void func_0BC398(int slot)
{
    RefreshSlot(slot, func_03CE40());
}
