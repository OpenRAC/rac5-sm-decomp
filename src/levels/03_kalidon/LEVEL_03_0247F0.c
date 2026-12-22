/* RAC5 role
 * Symbol: func_0247F0
 * Name: GetGadgetUpgradeProgress
 * Kind: inferred
 * Subsystem: Gadgets / Upgrades
 * Confidence: medium
 * Behavior: Returns how far a gadget is towards its next upgrade level as a
 *   value from 0 to 1. It divides a counter of the gadget record by the amount
 *   stored in the statistics of the current level, with a small constant that
 *   avoids a division by zero. Returns 0 when there is no further level.
 * Evidence: func_0244F8 returns the gadget record, func_0251A8 its upgrade
 *   level, func_0245A0 the statistics of a level, and func_0245F8 tests
 *   whether the next level index is below 8. An accepted menu function passes
 *   the result to a routine that draws icons. That the counter is experience
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0247F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0247F0 */
typedef struct {
    char pad_00[0x44];
    unsigned int earned_44;
} GadgetRecord;

typedef struct {
    char pad_00[0x20];
    unsigned int required_20;
} LevelStats;

extern long long func_0245F8(int slot, int bank);
extern GadgetRecord *func_0244F8(int slot, int bank);
extern int func_0251A8(int slot, int bank);
extern LevelStats *func_0245A0(int slot, int entry, int bank);

float func_0247F0(int slot, int bank)
{
    GadgetRecord *record;
    unsigned int required;
    float progress;

    if (!func_0245F8(slot, bank))
        return 0.0f;
    record = func_0244F8(slot, bank);
    required = func_0245A0(slot, func_0251A8(slot, bank), bank)->required_20;
    progress = (float)record->earned_44 / ((float)required + 0.000001f);
    if (progress > 1.0f)
        progress = 1.0f;
    return progress;
}
