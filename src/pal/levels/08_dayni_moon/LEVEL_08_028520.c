/* RAC5 role
 * Symbol: func_028520
 * Name: ApplyChallengeAward
 * Kind: descriptive
 * Subsystem: Challenges
 * Confidence: medium
 * Behavior: Rejects an out-of-range index. Otherwise adds the amount to
 *   the total and signals an update.
 * Evidence: The index check guards the addition and the call with 75.
 *   The units are unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x028618
 */
#define D_00235140 D_002843D0
#define func_028BD8 func_029150
#define D_001F3FAC D_0023CB2C
#define func_0B72D8 func_0C21C8
#include "challenge_award_callback_layout.h" /* sha256: 4699ceec812cae78f3d47a6c8fe01c633ec6ccff601ccbbebf67c686cc9f4a05 */

int func_028520(int amount)
{
    if (D_002843D0.index >= (unsigned int)func_029150())
        return 0;

    D_0023CB2C->total += amount;
    func_0C21C8(0x4B);
    return 1;
}
