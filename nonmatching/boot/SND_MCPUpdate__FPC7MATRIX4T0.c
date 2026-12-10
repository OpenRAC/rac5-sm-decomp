/* USA boot 0x01E91370. Update sound for the memory-card screen, breaking first if a level owns the sound system.
 * gnu-ee-trial-debug-break with Ps2EeAs. 56/56 linked bytes in a local trial; GNU as leaves out only the trailing alignment word.
 * The resumable `break 1` and its following `nop` need __builtin_rac5_debug_break from tools/compiler/patches/0056-rac5-resumable-debug-break.patch; the pinned compiler has no such builtin. Retained until that compiler route is reviewed and qualified.
 */
typedef struct { int state; } SoundCtrl;
extern SoundCtrl g_SoundCtrl;
typedef struct MATRIX4 MATRIX4;
extern void SND_Update__FPC7MATRIX4T0(const MATRIX4 *a, const MATRIX4 *b);

void SND_MCPUpdate__FPC7MATRIX4T0(const MATRIX4 *a, const MATRIX4 *b)
{
    if (g_SoundCtrl.state == 2)
        __builtin_rac5_debug_break();
    SND_Update__FPC7MATRIX4T0(a, b);
}
