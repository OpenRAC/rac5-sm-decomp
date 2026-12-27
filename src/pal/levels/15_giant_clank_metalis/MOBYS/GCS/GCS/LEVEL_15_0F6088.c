/* RAC5 role
 * Symbol: func_0F6088
 * Name: PlayTimedHelp
 * Kind: descriptive
 * Subsystem: Audio / Voice lines
 * Confidence: high
 * Behavior: Starts a Giant Clank help voice and sets a matching 125 frame countdown.
 *   Clears the early stop flag.
 * Evidence: PlayHelpVoice receives D_0016F188, -119 and 125. func_0F73D0 checks the same
 *   timer and flag.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0F72B0
 */
extern char D_002A8B58[];
extern char D_0016F188[];
extern unsigned char D_0015596C;
extern void func_094278(char *message, int code, unsigned int duration);

void func_0F6088(void)
{
    char *state = D_002A8B58;
    char *control = state + 0x40000;
    float *timer = (float *)(control + 0x4048);

    *timer = 125.0f;
    func_094278(D_0016F188, -119, 125);
    D_0015596C = 0;
}
