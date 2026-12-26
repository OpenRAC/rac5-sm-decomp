/* RAC5 role
 * Symbol: func_017268
 * Name: GetMatrixSlot
 * Kind: inferred
 * Subsystem: Graphics / Matrices
 * Confidence: medium
 * Behavior: Returns the address of one of the eight matrices behind
 *   D_0022F8F0. For an index of 8 or more the C returns nothing; retail then
 *   leaves 0, the result of the comparison, in the result register.
 * Evidence: func_017948 fills the eight matrices of 64 bytes. A written return
 *   of 0 gives other bytes with every form that was tried. The caller,
 *   func_18BEB0, passes indices below the count of func_0171B8 and does not test
 *   the result.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x017268; 5 other modules have the same
 *   shape
 */

extern char D_0022F8F0[];

char *func_017268(unsigned int i)
{
    if (i < 8)
        return D_0022F8F0 + i * 64;
}
