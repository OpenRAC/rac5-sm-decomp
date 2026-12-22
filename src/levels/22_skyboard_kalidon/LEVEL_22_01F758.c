/* RAC5 role
 * Symbol: func_01F758
 * Name: GetGadgetUpgradeProgress
 * Kind: inferred
 * Subsystem: Gadgets / Upgrades
 * Confidence: medium
 * Behavior: Returns how far a gadget is towards its next upgrade level as a
 *   value from 0 to 1. It divides a counter of the gadget record by the amount
 *   stored in the statistics of the current level, with a small constant that
 *   avoids a division by zero. Returns 0 when there is no further level.
 * Evidence: func_01F460 returns the gadget record, func_0200B8 its upgrade
 *   level, func_01F508 the statistics of a level, and func_01F560 tests
 *   whether the next level index is below 8. An accepted menu function passes
 *   the result to a routine that draws icons. That the counter is experience
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x01F758; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x01F758 */
typedef struct {
    char pad_00[0x44];
    unsigned int earned_44;
} GadgetRecord;

typedef struct {
    char pad_00[0x20];
    unsigned int required_20;
} LevelStats;

extern long long func_01F560(int slot, int bank);
extern GadgetRecord *func_01F460(int slot, int bank);
extern int func_0200B8(int slot, int bank);
extern LevelStats *func_01F508(int slot, int entry, int bank);

float func_01F758(int slot, int bank)
{
    GadgetRecord *record;
    unsigned int required;
    float progress;

    if (!func_01F560(slot, bank))
        return 0.0f;
    record = func_01F460(slot, bank);
    required = func_01F508(slot, func_0200B8(slot, bank), bank)->required_20;
    progress = (float)record->earned_44 / ((float)required + 0.000001f);
    if (progress > 1.0f)
        progress = 1.0f;
    return progress;
}
