/* RAC5 role
 * Symbol: func_0A08C8
 * Name: SetGraphicsStateEnable
 * Kind: inferred
 * Subsystem: Graphics / State
 * Confidence: medium
 * Behavior: Stores the enable byte of a graphics state and writes its first
 *   word back unchanged. It returns 1 when the byte is set; otherwise the C
 *   returns nothing, and retail leaves the upper half of the address of the
 *   state in the result register.
 * Evidence: The callers of this module do not read the result.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0A08C8; 18 other modules have the same
 *   shape
 */

#include "graphics_state_enable_layout.h" /* sha256: 4d55a5f0b746ad74903e526c11e0980cd0aa378a2c1e6d8dd49df500f756f0d7 */

int func_0A08C8(int flag)
{
#include "graphics_state_enable_body.h" /* sha256: 3307af77fe56361253018a03278ae75f258b1f93b1b50405c5ca288a17125d98 */
}
