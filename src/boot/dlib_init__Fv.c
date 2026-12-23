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
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */

extern u128 g_cntTag;

void dlib_init__Fv(void)
{
    u128 *tag = &g_cntTag;

    *tag = qpack(0, 0, 0, 0x10000001);
}
