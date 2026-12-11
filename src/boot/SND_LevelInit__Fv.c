/* USA boot 0x01E90D38. Mark the sound system as level-owned, breaking first if it is already active, then initialise it.
 * gnu-ee-trial-debug-break with Ps2EeAs: all 56 bytes are exact in the complete boot gate; GNU as leaves out only the trailing alignment word. The resumable `break 1` and its following `nop` come from __builtin_rac5_debug_break (tools/compiler/patches/0056-rac5-resumable-debug-break.patch); the pinned compiler has no such builtin.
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
