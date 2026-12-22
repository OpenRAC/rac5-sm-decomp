/* RAC5 role
 * Symbol: func_0C1A80
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_040508 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0C1D58.
 * Evidence: D_002456C0 over D_002456B8 is the ratio drawn as the progress
 *   bar, D_00245870 and D_00245878 hold the previously shown pair, and
 *   func_028618 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C1A80; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C1A80 */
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

extern Player D_002843D0;
extern Progress *D_0023CB2C;
extern float D_002456B8[];
extern float D_002456C0[];
extern int D_002456C8[];
extern int D_002456D0[];
extern int D_002456D8[];
extern float D_00245870[];
extern float D_00245878[];

extern Health func_040508(void);
extern LevelEntry *func_028618(unsigned int index);
extern void func_0C1D58(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_002456C0[slot] = health.current;
    D_002456B8[slot] = health.maximum;
    entry = func_028618(D_002843D0.level);
    next = func_028618(D_002843D0.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_002456C8[slot] = 0;
        D_002456D0[slot] = 100;
        D_002456D8[slot] = 100;
    } else {
        D_002456D8[slot] = D_0023CB2C->experience;
        D_002456C8[slot] = entry->experience;
        D_002456D0[slot] = next->experience;
    }
    if (D_00245870[slot] != health.current || D_00245878[slot] != health.maximum) {
        D_002456C0[slot] = health.current;
        D_00245870[slot] = health.current;
        D_002456B8[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_002456B8[slot] = maximum;
        D_00245878[slot] = maximum;
        func_0C1D58();
    }
}

void func_0C1A80(int slot)
{
    RefreshSlot(slot, func_040508());
}
