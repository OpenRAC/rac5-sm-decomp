/* RAC5 role
 * Symbol: func_026F00
 * Name: ApplyChallengeAward
 * Kind: descriptive
 * Subsystem: Challenges
 * Confidence: medium
 * Behavior: Rejects an out-of-range index. Otherwise adds the amount to
 *   the total and signals an update.
 * Evidence: The index check guards the addition and the call with 75.
 *   The units are unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x026FF8
 */
#define D_00235140 D_0021C8C0
#define func_028BD8 func_027A40
#define D_001F3FAC D_001DDDAC
#define func_0B72D8 func_0B4588
#include "challenge_award_callback_layout.h" /* sha256: 4699ceec812cae78f3d47a6c8fe01c633ec6ccff601ccbbebf67c686cc9f4a05 */

int func_026F00(int amount)
{
    if (D_0021C8C0.index >= (unsigned int)func_027A40())
        return 0;

    D_001DDDAC->total += amount;
    func_0B4588(0x4B);
    return 1;
}
