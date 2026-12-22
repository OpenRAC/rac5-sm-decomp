/* RAC5 role
 * Symbol: func_09F878
 * Name: IsPrintableCharacter
 * Kind: inferred
 * Subsystem: Text / Font
 * Confidence: medium
 * Behavior: Returns 1 for 0x2122 and for every code below 0x100 except 0x7F,
 *   seven codes in 0xA0 to 0xAF and all of 0xB0 to 0xBF other than 0xB2 and
 *   0xBF. Returns 0 for the excluded codes and for every other code from 0x100
 *   on.
 * Evidence: The high digit of the code selects a test of the low digit, and
 *   digit 0xA uses a 16-entry table. The accepted codes match a Latin-1 font
 *   with a trademark sign. Its callers are not reviewed.
 * Scope: SCUS_976.15, 21 module placements
 */
int func_09F878(unsigned short a0)
{
    int a1 = 1;

    if (a0 != 0x2122) {
        if (a0 >= 0x100) {
            a1 = 0;
        } else {
            unsigned int hi = a0 >> 4;
            unsigned int lo = a0 & 0xF;
            switch (hi) {
            case 7:
                if (lo == 0xF) {
                    a1 = 0;
                }
                break;
            case 10:
                switch (lo) {
                case 0:
                case 6:
                case 8:
                case 10:
                case 11:
                case 12:
                case 15:
                    a1 = 0;
                    break;
                }
                break;
            case 11:
                if (lo != 2 && lo != 0xF) {
                    a1 = 0;
                }
                break;
            }
        }
    }
    return a1;
}
