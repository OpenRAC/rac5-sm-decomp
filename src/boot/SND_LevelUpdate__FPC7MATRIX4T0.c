/* RAC5 role
 * Symbol: SND_LevelUpdate__FPC7MATRIX4T0
 * Name: SND_LevelUpdate
 * Kind: recovered
 * Subsystem: Sound / Update
 * Confidence: high
 * Behavior: Stops in the debugger when the sound system does not belong to a
 *   level, then updates the sound with the two matrices and returns the
 *   result of that update.
 * Evidence: The boot symbol table names this address. The tail call goes to
 *   SND_Update__FPC7MATRIX4T0, which returns 1. LEVEL_01:0x0BB950, the frame
 *   of a menu screen, matches only when the call has a result.
 * Scope: SCUS_976.15, BOOT 0x01E913A8, one placement
 */

/* USA boot 0x01E913A8. Update level sound, breaking first if a level does not own the sound system.
 * gnu-ee-trial-debug-break with Ps2EeAs: all 56 bytes are exact in the complete boot gate; GNU as leaves out only the trailing alignment word. The resumable `break 1` and its following `nop` come from __builtin_rac5_debug_break (tools/compiler/patches/0056-rac5-resumable-debug-break.patch); the pinned compiler has no such builtin.
 */
typedef struct { int state; } SoundCtrl;
extern SoundCtrl g_SoundCtrl;
typedef struct MATRIX4 MATRIX4;
extern int SND_Update__FPC7MATRIX4T0(const MATRIX4 *a, const MATRIX4 *b);

int SND_LevelUpdate__FPC7MATRIX4T0(const MATRIX4 *a, const MATRIX4 *b)
{
    if (g_SoundCtrl.state != 2)
        __builtin_rac5_debug_break();
    return SND_Update__FPC7MATRIX4T0(a, b);
}
