/* RAC5 role
 * Symbol: func_0226F8
 * Name: GetGadgetUpgradeProgress
 * Kind: inferred
 * Subsystem: Gadgets / Upgrades
 * Confidence: medium
 * Behavior: Returns how far a gadget is towards its next upgrade level as a
 *   value from 0 to 1. It divides a counter of the gadget record by the amount
 *   stored in the statistics of the current level, with a small constant that
 *   avoids a division by zero. Returns 0 when there is no further level.
 * Evidence: func_022400 returns the gadget record, func_023058 its upgrade
 *   level, func_0224A8 the statistics of a level, and func_022500 tests
 *   whether the next level index is below 8. An accepted menu function passes
 *   the result to a routine that draws icons. That the counter is experience
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0226F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0226F8 */
typedef struct {
    char pad_00[0x44];
    unsigned int earned_44;
} GadgetRecord;

typedef struct {
    char pad_00[0x20];
    unsigned int required_20;
} LevelStats;

extern long long func_022500(int slot, int bank);
extern GadgetRecord *func_022400(int slot, int bank);
extern int func_023058(int slot, int bank);
extern LevelStats *func_0224A8(int slot, int entry, int bank);

float func_0226F8(int slot, int bank)
{
    GadgetRecord *record;
    unsigned int required;
    float progress;

    if (!func_022500(slot, bank))
        return 0.0f;
    record = func_022400(slot, bank);
    required = func_0224A8(slot, func_023058(slot, bank), bank)->required_20;
    progress = (float)record->earned_44 / ((float)required + 0.000001f);
    if (progress > 1.0f)
        progress = 1.0f;
    return progress;
}
