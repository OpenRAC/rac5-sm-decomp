/* RAC5 role
 * Symbol: dlib_init__Fv
 * Name: dlib_init
 * Kind: recovered
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Sets up the shared tag that starts every inline block of a
 *   display list. The tag says that one quadword follows it.
 * Evidence: The function name and g_cntTag come from the retail symbols.
 *   Many drawing functions copy g_cntTag into their list before they add
 *   commands.
 * Scope: SCUS_976.15, BOOT 0x01E93A30, one placement
 */

/* USA boot 0x01E93A30, 52 bytes. */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */

extern u128 g_cntTag;

void dlib_init__Fv(void)
{
    u128 *tag = &g_cntTag;

    *tag = qpack(0, 0, 0, 0x10000001);
}
