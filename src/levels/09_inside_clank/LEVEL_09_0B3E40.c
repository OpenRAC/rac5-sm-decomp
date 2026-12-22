/* RAC5 role
 * Symbol: func_0B3E40
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_0378E0 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0B4118.
 * Evidence: D_001E6600 over D_001E65F8 is the ratio drawn as the progress
 *   bar, D_001E67B0 and D_001E67B8 hold the previously shown pair, and
 *   func_026FF8 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B3E40; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B3E40 */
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

extern Player D_0021C8C0;
extern Progress *D_001DDDAC;
extern float D_001E65F8[];
extern float D_001E6600[];
extern int D_001E6608[];
extern int D_001E6610[];
extern int D_001E6618[];
extern float D_001E67B0[];
extern float D_001E67B8[];

extern Health func_0378E0(void);
extern LevelEntry *func_026FF8(unsigned int index);
extern void func_0B4118(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_001E6600[slot] = health.current;
    D_001E65F8[slot] = health.maximum;
    entry = func_026FF8(D_0021C8C0.level);
    next = func_026FF8(D_0021C8C0.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_001E6608[slot] = 0;
        D_001E6610[slot] = 100;
        D_001E6618[slot] = 100;
    } else {
        D_001E6618[slot] = D_001DDDAC->experience;
        D_001E6608[slot] = entry->experience;
        D_001E6610[slot] = next->experience;
    }
    if (D_001E67B0[slot] != health.current || D_001E67B8[slot] != health.maximum) {
        D_001E6600[slot] = health.current;
        D_001E67B0[slot] = health.current;
        D_001E65F8[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_001E65F8[slot] = maximum;
        D_001E67B8[slot] = maximum;
        func_0B4118();
    }
}

void func_0B3E40(int slot)
{
    RefreshSlot(slot, func_0378E0());
}
