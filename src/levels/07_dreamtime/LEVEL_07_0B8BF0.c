/* RAC5 role
 * Symbol: func_0B8BF0
 * Name: RefreshPlayerStatusSlot
 * Kind: descriptive
 * Subsystem: HUD / Player status
 * Confidence: medium
 * Behavior: Copies the two values returned by func_03B8E0 (current and
 *   maximum health) into the slot's display arrays, then fills the slot's
 *   progress value and its range from the entries of the current and next
 *   level, or 0 and 100 when either entry is missing or the range is empty.
 *   When the health pair differs from the last recorded one it records it,
 *   replaces a zero maximum by 1.0 and redraws the gauges through func_0B8EC8.
 * Evidence: D_00210B00 over D_00210AF8 is the ratio drawn as the progress
 *   bar, D_00210CB0 and D_00210CB8 hold the previously shown pair, and
 *   func_028350 returns the table entry of a level. That the level table holds
 *   experience thresholds is inferred from its use with the player's level
 *   field.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B8BF0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B8BF0 */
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

extern Player D_0024AA40;
extern Progress *D_002082AC;
extern float D_00210AF8[];
extern float D_00210B00[];
extern int D_00210B08[];
extern int D_00210B10[];
extern int D_00210B18[];
extern float D_00210CB0[];
extern float D_00210CB8[];

extern Health func_03B8E0(void);
extern LevelEntry *func_028350(unsigned int index);
extern void func_0B8EC8(void);

static __inline__ void RefreshSlot(int slot, Health health)
{
    LevelEntry *entry;
    LevelEntry *next;
    float maximum;

    D_00210B00[slot] = health.current;
    D_00210AF8[slot] = health.maximum;
    entry = func_028350(D_0024AA40.level);
    next = func_028350(D_0024AA40.level + 1);
    if (entry == 0 || next == 0 || entry->experience >= next->experience) {
        D_00210B08[slot] = 0;
        D_00210B10[slot] = 100;
        D_00210B18[slot] = 100;
    } else {
        D_00210B18[slot] = D_002082AC->experience;
        D_00210B08[slot] = entry->experience;
        D_00210B10[slot] = next->experience;
    }
    if (D_00210CB0[slot] != health.current || D_00210CB8[slot] != health.maximum) {
        D_00210B00[slot] = health.current;
        D_00210CB0[slot] = health.current;
        D_00210AF8[slot] = health.maximum;
        maximum = health.maximum == 0.0f ? 1.0f : health.maximum;
        D_00210AF8[slot] = maximum;
        D_00210CB8[slot] = maximum;
        func_0B8EC8();
    }
}

void func_0B8BF0(int slot)
{
    RefreshSlot(slot, func_03B8E0());
}
