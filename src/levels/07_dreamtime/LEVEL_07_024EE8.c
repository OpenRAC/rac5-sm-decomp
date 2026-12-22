/* RAC5 role
 * Symbol: func_024EE8
 * Name: GetGadgetUpgradeProgress
 * Kind: inferred
 * Subsystem: Gadgets / Upgrades
 * Confidence: medium
 * Behavior: Returns how far a gadget is towards its next upgrade level as a
 *   value from 0 to 1. It divides a counter of the gadget record by the amount
 *   stored in the statistics of the current level, with a small constant that
 *   avoids a division by zero. Returns 0 when there is no further level.
 * Evidence: func_024BF0 returns the gadget record, func_0258A0 its upgrade
 *   level, func_024C98 the statistics of a level, and func_024CF0 tests
 *   whether the next level index is below 8. An accepted menu function passes
 *   the result to a routine that draws icons. That the counter is experience
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x024EE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x024EE8 */
typedef struct {
    char pad_00[0x44];
    unsigned int earned_44;
} GadgetRecord;

typedef struct {
    char pad_00[0x20];
    unsigned int required_20;
} LevelStats;

extern long long func_024CF0(int slot, int bank);
extern GadgetRecord *func_024BF0(int slot, int bank);
extern int func_0258A0(int slot, int bank);
extern LevelStats *func_024C98(int slot, int entry, int bank);

float func_024EE8(int slot, int bank)
{
    GadgetRecord *record;
    unsigned int required;
    float progress;

    if (!func_024CF0(slot, bank))
        return 0.0f;
    record = func_024BF0(slot, bank);
    required = func_024C98(slot, func_0258A0(slot, bank), bank)->required_20;
    progress = (float)record->earned_44 / ((float)required + 0.000001f);
    if (progress > 1.0f)
        progress = 1.0f;
    return progress;
}
