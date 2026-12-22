/* RAC5 role
 * Symbol: func_0B1460
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_037B28 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0B1738.
 * Evidence: D_001EB700 over D_001EB6F8 is the ratio drawn as the progress
 *   bar, D_001EB8B0 and D_001EB8B8 hold the previously shown pair, and
 *   func_0265A0 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B1460; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B1460 */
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

extern Player D_00221EC0;
extern Progress *D_001E2EAC;
extern float D_001EB6F8[];
extern float D_001EB700[];
extern int D_001EB708[];
extern int D_001EB710[];
extern int D_001EB718[];
extern float D_001EB8B0[];
extern float D_001EB8B8[];

extern Health func_037B28(void);
extern LevelEntry *func_0265A0(unsigned int index);
extern void func_0B1738(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_001EB700[slot] = health.current;
    D_001EB6F8[slot] = health.maximum;
    entry = func_0265A0(D_00221EC0.level);
    next = func_0265A0(D_00221EC0.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_001EB708[slot] = 0;
        D_001EB710[slot] = 100;
        D_001EB718[slot] = 100;
    } else {
        D_001EB718[slot] = D_001E2EAC->experience;
        D_001EB708[slot] = entry->experience;
        D_001EB710[slot] = next->experience;
    }
    if (D_001EB8B0[slot] != health.current || D_001EB8B8[slot] != health.maximum) {
        D_001EB700[slot] = health.current;
        D_001EB8B0[slot] = health.current;
        D_001EB6F8[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_001EB6F8[slot] = maximum;
        D_001EB8B8[slot] = maximum;
        func_0B1738();
    }
}

void func_0B1460(int slot)
{
    RefreshSlot(slot, func_037B28());
}
