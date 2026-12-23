/* RAC5 role
 * Symbol: func_01EBFB60
 * Name: ConvertCardResult
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Turns a result of the memory card library into an error of the
 *   file layer. Zero and positive values pass unchanged; -2, -3, -4, -5 and -7
 *   have codes of their own, values below -9 become -19 and the rest -1024.
 * Evidence: Eight operations of the memory card driver end with this call on
 *   the result of sceMcSync. The meaning of the single codes is not stated
 *   here.
 * Scope: SCUS_976.15, BOOT 0x01EBFB60, one placement
 */

/* USA boot 0x01EBFB60, 116 bytes. */
int func_01EBFB60(int result)
{
    if (result >= 0)
        return result;
    if (result < -9)
        return -0x13;
    switch (result) {
    case -2:
        return -0x402;
    case -4:
        return -2;
    case -5:
        return -9;
    case -3:
        return -0x1C;
    case -7:
        return -0x18;
    default:
        return -0x400;
    }
}
