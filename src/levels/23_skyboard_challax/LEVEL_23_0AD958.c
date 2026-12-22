/* RAC5 role
 * Symbol: func_0AD958
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_0348E0 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0ADC30.
 * Evidence: D_001CFC00 over D_001CFBF8 is the ratio drawn as the progress
 *   bar, D_001CFDB0 and D_001CFDB8 hold the previously shown pair, and
 *   func_025D48 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0AD958; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0AD958 */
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

extern Player D_002025C0;
extern Progress *D_001C73AC;
extern float D_001CFBF8[];
extern float D_001CFC00[];
extern int D_001CFC08[];
extern int D_001CFC10[];
extern int D_001CFC18[];
extern float D_001CFDB0[];
extern float D_001CFDB8[];

extern Health func_0348E0(void);
extern LevelEntry *func_025D48(unsigned int index);
extern void func_0ADC30(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_001CFC00[slot] = health.current;
    D_001CFBF8[slot] = health.maximum;
    entry = func_025D48(D_002025C0.level);
    next = func_025D48(D_002025C0.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_001CFC08[slot] = 0;
        D_001CFC10[slot] = 100;
        D_001CFC18[slot] = 100;
    } else {
        D_001CFC18[slot] = D_001C73AC->experience;
        D_001CFC08[slot] = entry->experience;
        D_001CFC10[slot] = next->experience;
    }
    if (D_001CFDB0[slot] != health.current || D_001CFDB8[slot] != health.maximum) {
        D_001CFC00[slot] = health.current;
        D_001CFDB0[slot] = health.current;
        D_001CFBF8[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_001CFBF8[slot] = maximum;
        D_001CFDB8[slot] = maximum;
        func_0ADC30();
    }
}

void func_0AD958(int slot)
{
    RefreshSlot(slot, func_0348E0());
}
