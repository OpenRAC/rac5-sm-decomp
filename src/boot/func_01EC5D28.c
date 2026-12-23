/* RAC5 role
 * Symbol: func_01EC5D28
 * Name: PackedDecimalToBinary
 * Kind: descriptive
 * Subsystem: Clock / Local time
 * Confidence: high
 * Behavior: Converts one byte of packed decimal digits to its binary value.
 * Evidence: It subtracts six times the upper digit, the reverse of
 *   func_01EC5CF8. The body at 0x01EC5D48 applies it to the six fields of a
 *   clock record.
 * Scope: SCUS_976.15, BOOT 0x01EC5D28, one placement
 */

/* USA boot 0x01EC5D28, 32 bytes. */
unsigned char func_01EC5D28(unsigned char value)
{
    unsigned char tens = value >> 4;
    unsigned char excess = tens * 6;

    return value - excess;
}
