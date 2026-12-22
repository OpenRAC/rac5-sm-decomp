/* RAC5 role
 * Symbol: func_01EC88
 * Name: GetGadgetUpgradeProgress
 * Kind: inferred
 * Subsystem: Gadgets / Upgrades
 * Confidence: medium
 * Behavior: Returns how far a gadget is towards its next upgrade level as a
 *   value from 0 to 1. It divides a counter of the gadget record by the amount
 *   stored in the statistics of the current level, with a small constant that
 *   avoids a division by zero. Returns 0 when there is no further level.
 * Evidence: func_01E990 returns the gadget record, func_01F5E8 its upgrade
 *   level, func_01EA38 the statistics of a level, and func_01EA90 tests
 *   whether the next level index is below 8. An accepted menu function passes
 *   the result to a routine that draws icons. That the counter is experience
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01EC88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x01EC88 */
typedef struct {
    char pad_00[0x44];
    unsigned int earned_44;
} GadgetRecord;

typedef struct {
    char pad_00[0x20];
    unsigned int required_20;
} LevelStats;

extern long long func_01EA90(int slot, int bank);
extern GadgetRecord *func_01E990(int slot, int bank);
extern int func_01F5E8(int slot, int bank);
extern LevelStats *func_01EA38(int slot, int entry, int bank);

float func_01EC88(int slot, int bank)
{
    GadgetRecord *record;
    unsigned int required;
    float progress;

    if (!func_01EA90(slot, bank))
        return 0.0f;
    record = func_01E990(slot, bank);
    required = func_01EA38(slot, func_01F5E8(slot, bank), bank)->required_20;
    progress = (float)record->earned_44 / ((float)required + 0.000001f);
    if (progress > 1.0f)
        progress = 1.0f;
    return progress;
}
