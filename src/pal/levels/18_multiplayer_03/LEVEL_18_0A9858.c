/* RAC5 role
 * Symbol: func_0A9858
 * Name: LeaveMultiplayerPause
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Restores the saved player mode, resumes positional and streaming audio and
 *   clears the pause state. Usually delays menu input for 16 frames.
 * Evidence: func_020B88 receives D_1ABF08. Both sound pause calls pass zero, and mode 1
 *   skips func_0B83B8.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0AA4D0
 */
extern char D_276CF0[], D_1E4410[];
extern int D_1ABF08, D_1ABF14;
extern void func_0B83B8(unsigned char value);
extern void func_020B88(char *object, int value);
extern void func_0AA970(void), func_0AA8B0(void), func_0A97F8(void);
extern int func_10F6E8(void);
extern void SND_PausePositionalSounds__Fb(int paused);
extern int SND_PauseAtrac__Fbi(int paused, int channel);
void func_0A9858(void)
{
    char *state = D_276CF0;
    if (*(int *)(state + 0x10) != 1)
        func_0B83B8(16);
    func_020B88(D_1E4410, D_1ABF08);
    func_0AA970();
    func_0AA8B0();
    SND_PausePositionalSounds__Fb(0);
    SND_PauseAtrac__Fbi(0, -1);
    D_1ABF14 = 0;
    func_0A97F8();
    *(int *)(state + 4) = 0;
    func_10F6E8();
    *(int *)(state + 0x58) = 0;
}
