/* RAC5 role
 * Symbol: func_027DD8
 * Name: ApplyChallengeAward
 * Kind: descriptive
 * Subsystem: Challenges
 * Confidence: medium
 * Behavior: Rejects an out-of-range index. Otherwise adds the amount to
 *   the total and signals an update.
 * Evidence: The index check guards the addition and the call with 75.
 *   The units are unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x027ED0
 */
#define D_00235140 D_0024FFC0
#define func_028BD8 func_0289D0
#define D_001F3FAC D_0020C62C
#define func_0B72D8 func_0B70C0
#include "challenge_award_callback_layout.h" /* sha256: 4699ceec812cae78f3d47a6c8fe01c633ec6ccff601ccbbebf67c686cc9f4a05 */

int func_027DD8(int amount)
{
    if (D_0024FFC0.index >= (unsigned int)func_0289D0())
        return 0;

    D_0020C62C->total += amount;
    func_0B70C0(0x4B);
    return 1;
}
