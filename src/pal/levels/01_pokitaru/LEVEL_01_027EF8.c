/* RAC5 role
 * Symbol: func_027EF8
 * Name: CreditChallengeAward
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Reject an out-of-range challenge index. Otherwise add the amount to the
 *   total, request 75 ticks and return success.
 * Evidence: func_017318 registers this callback. func_028BD8 supplies the limit and
 *   func_0B72D8 receives the timer value. The award unit is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x027FF0
 */
#include "challenge_award_callback_layout.h" /* sha256: 4699ceec812cae78f3d47a6c8fe01c633ec6ccff601ccbbebf67c686cc9f4a05 */

int func_027EF8(int amount)
{
    if (D_00235140.index >= (unsigned int)func_028BD8())
        return 0;

    D_001F3FAC->total += amount;
    func_0B72D8(0x4B);
    return 1;
}
