/* RAC5 role
 * Symbol: func_0A9DC0
 * Name: LeaveMultiplayerPause
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Restores the saved player mode, resumes positional and streaming audio and
 *   clears the pause state. Usually delays menu input for 16 frames.
 * Evidence: func_020EC0 receives D_19E088. Both sound pause calls pass zero, and mode 1
 *   skips func_0B8920.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0AAA38
 */
extern char D_267C70[], D_1D5390[];
extern int D_19E088, D_19E094;
extern void func_0B8920(unsigned char value);
extern void func_020EC0(char *object, int value);
extern void func_0AAED8(void), func_0AAE18(void), func_0A9D60(void);
extern int func_10FFB0(void);
extern void SND_PausePositionalSounds__Fb(int paused);
extern int SND_PauseAtrac__Fbi(int paused, int channel);
void func_0A9DC0(void)
{
    char *state = D_267C70;
    if (*(int *)(state + 0x10) != 1)
        func_0B8920(16);
    func_020EC0(D_1D5390, D_19E088);
    func_0AAED8();
    func_0AAE18();
    SND_PausePositionalSounds__Fb(0);
    SND_PauseAtrac__Fbi(0, -1);
    D_19E094 = 0;
    func_0A9D60();
    *(int *)(state + 4) = 0;
    func_10FFB0();
    *(int *)(state + 0x58) = 0;
}
