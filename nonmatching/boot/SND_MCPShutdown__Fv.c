/* USA boot 0x01E91030. Shut the sound system down for the memory-card screen, breaking first if a level owns it.
 * gnu-ee-trial-debug-break with Ps2EeAs. 72/72 linked bytes in a local trial; GNU as leaves out only the trailing alignment word.
 * The resumable `break 1` and its following `nop` need __builtin_rac5_debug_break from tools/compiler/patches/0056-rac5-resumable-debug-break.patch; the pinned compiler has no such builtin. Retained until that compiler route is reviewed and qualified.
 */
typedef struct { int state; } SoundCtrl;
extern SoundCtrl g_SoundCtrl;
extern void SND_Shutdown__Fv(void);

void SND_MCPShutdown__Fv(void)
{
    if (g_SoundCtrl.state == 2)
        __builtin_rac5_debug_break();
    SND_Shutdown__Fv();
    g_SoundCtrl.state = 0;
}
