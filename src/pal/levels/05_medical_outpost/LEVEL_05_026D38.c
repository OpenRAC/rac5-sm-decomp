/* RAC5 role
 * Symbol: func_026D38
 * Name: ApplyChallengeAward
 * Kind: descriptive
 * Subsystem: Challenges
 * Confidence: medium
 * Behavior: Rejects an out-of-range index. Otherwise adds the amount to
 *   the total and signals an update.
 * Evidence: The index check guards the addition and the call with 75.
 *   The units are unknown.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x026E30
 */
#define D_00235140 D_00220E40
#define func_028BD8 func_027850
#define D_001F3FAC D_001E332C
#define func_0B72D8 func_0B5880
#include "challenge_award_callback_layout.h" /* sha256: 4699ceec812cae78f3d47a6c8fe01c633ec6ccff601ccbbebf67c686cc9f4a05 */

int func_026D38(int amount)
{
    if (D_00220E40.index >= (unsigned int)func_027850())
        return 0;

    D_001E332C->total += amount;
    func_0B5880(0x4B);
    return 1;
}
