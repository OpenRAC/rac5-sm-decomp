/* RAC5 role
 * Symbol: func_021DD8
 * Name: ApplyChallengeAward
 * Kind: descriptive
 * Subsystem: Challenges
 * Confidence: medium
 * Behavior: Rejects an out-of-range index. Otherwise adds the amount to
 *   the total and signals an update.
 * Evidence: The index check guards the addition and the call with 75.
 *   The units are unknown.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x021E40, LEVEL_21.REL + 0x021E40
 */
#define D_00235140 D_0017D2C0
#define func_028BD8 func_022790
#define D_001F3FAC D_00148C2C
#define func_0B72D8 func_097898
#include "challenge_award_callback_layout.h" /* sha256: 4699ceec812cae78f3d47a6c8fe01c633ec6ccff601ccbbebf67c686cc9f4a05 */

int func_021DD8(int amount)
{
    if (D_0017D2C0.index >= (unsigned int)func_022790())
        return 0;

    D_00148C2C->total += amount;
    func_097898(0x4B);
    return 1;
}
