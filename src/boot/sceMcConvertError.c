/* RAC5 role
 * Symbol: sceMcConvertError
 * Name: sceMcConvertError
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Translates the result of a memory card command into an error
 *   code. Results of zero or more are returned unchanged and command 32 always
 *   gives 0. Negative results give codes of the form 0x8108xxxx; for results
 *   -3 to -6 the code also depends on the command number. Unknown results give
 *   0x81080013.
 * Evidence: The boot symbol table names this address and the two arguments
 *   match the command and result that sceMcSync reports. The test for result
 *   -43 is inferred: the program keeps a separate return for -42 in front of
 *   an equal default, which shows that another test stood there, but not its
 *   value.
 * Scope: SCUS_976.15, BOOT 0x01EC53B8, one placement
 */

/* USA boot 0x01EC53B8, 880 bytes. */
int sceMcConvertError(int command, int result)
{
    if (result >= 0)
        return result;
    if (command == 32)
        return 0;
    if (result == -1)
        return 0x81089003;
    if (result == -2)
        return 0x8108002F;
    if (result == -3) {
        if (command == 5)
            return 5;
        if (command == 22)
            return 5;
        return 0x8108001C;
    }
    if (result == -4) {
        if (command == 15)
            return 0x81080002;
        if (command == 12)
            return 0x81080002;
        if (command == 13)
            return 0x81080002;
        if (command == 2)
            return 0x81080002;
        if (command == 11)
            return 0x81080011;
        if (command == 19)
            return 0x81080002;
        if (command == 10)
            return 0x81080009;
        if (command == 5)
            return 0x81080009;
        if (command == 22)
            return 0x81080009;
        if (command == 3)
            return 0x81080009;
        if (command == 4)
            return 0x81080009;
        if (command == 6)
            return 0x81080009;
        if (command == 27)
            return 0x81080009;
        return 0x81080002;
    }
    if (result == -5) {
        if (command == 13)
            return 0x8108000D;
        if (command == 18)
            return 0x8108000D;
        if (command == 2)
            return 0x8108000D;
        if (command == 5)
            return 0x8108000D;
        if (command == 22)
            return 0x8108000D;
        if (command == 6)
            return 0x8108000D;
        if (command == 27)
            return 0x8108000D;
        return 0x8108006F;
    }
    if (result == -6) {
        if (command == 13)
            return 0x81080005;
        if (command == 12)
            return 0x81080005;
        return 0x8108005A;
    }
    if (result == -7)
        return 0x81080018;
    if (result == -8)
        return 0x81080005;
    if (result == -100)
        return 0x81088001;
    if (result == -101)
        return 0x81088003;
    if (result == -91)
        return 0x8108800A;
    if (result == -120)
        return 0x81088009;
    if (result == -121)
        return 0x81088009;
    if (result == -200)
        return 0x81080010;
    if (result == -210)
        return 0x81080016;
    if (result == -403)
        return 0x81080016;
    if (result == -9)
        return 0x81080005;
    if (result == -10)
        return 0x81080013;
    if (result == -11)
        return 0x81080013;
    if (result == -12)
        return 0x81080013;
    if (result == -13)
        return 0x81080013;
    if (result == -14)
        return 0x81080013;
    if (result == -15)
        return 0x81080013;
    if (result == -40)
        return 0x81080005;
    if (result == -41)
        return 0x81080013;
    if (result == -42)
        return 0x81080013;
    /* The program keeps a block for -42 of its own at 0x01EC5704 to 0x01EC5717 (bne, nop, lui, b, ori) in
     * front of an equal default at 0x01EC5718 (lui, ori). Without one more test between them the two are one
     * block and these five instructions are gone. The value -43 is inferred, the next one of the series
     * -40, -41, -42; it leaves no instruction. */
    if (result == -43)
        return 0x81080013; /* FAKEMATCH: the test returns what the line below returns; it only keeps the block for -42 apart from the equal default; without it the code is 20 bytes shorter */
    return 0x81080013;
}
