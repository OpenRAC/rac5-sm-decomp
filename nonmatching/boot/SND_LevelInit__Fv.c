/* USA boot 0x01E90D38. Mark the sound system as level-owned, breaking first if it is already active, then initialise it.
 * gnu-ee-trial-debug-break with Ps2EeAs. 56/56 linked bytes in a local trial; GNU as leaves out only the trailing alignment word.
 * The resumable `break 1` and its following `nop` need __builtin_rac5_debug_break from tools/compiler/patches/0056-rac5-resumable-debug-break.patch; the pinned compiler has no such builtin. Retained until that compiler route is reviewed and qualified.
 */
typedef struct { int state; } SoundCtrl;
extern SoundCtrl g_SoundCtrl;
extern void SND_Init__Fv(void);

void SND_LevelInit__Fv(void)
{
    if (g_SoundCtrl.state != 0)
        __builtin_rac5_debug_break();
    g_SoundCtrl.state = 2;
    SND_Init__Fv();
}
