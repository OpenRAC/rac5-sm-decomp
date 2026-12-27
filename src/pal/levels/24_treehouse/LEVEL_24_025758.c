/* RAC5 role
 * Symbol: func_025758
 * Name: ApplyChallengeAward
 * Kind: descriptive
 * Subsystem: Challenges
 * Confidence: medium
 * Behavior: Rejects an out-of-range index. Otherwise adds the amount to
 *   the total and signals an update.
 * Evidence: The index check guards the addition and the call with 75.
 *   The units are unknown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0257F0
 */
#define D_00235140 D_00201040
#define func_028BD8 func_026118
#define D_001F3FAC D_001C4C2C
#define func_0B72D8 func_0B0B68
#include "challenge_award_callback_layout.h" /* sha256: 4699ceec812cae78f3d47a6c8fe01c633ec6ccff601ccbbebf67c686cc9f4a05 */

int func_025758(int amount)
{
    if (D_00201040.index >= (unsigned int)func_026118())
        return 0;

    D_001C4C2C->total += amount;
    func_0B0B68(0x4B);
    return 1;
}
