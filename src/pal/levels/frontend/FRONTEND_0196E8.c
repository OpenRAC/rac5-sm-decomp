/* RAC5 role
 * Symbol: func_0196E8
 * Name: ConfirmNewGame
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: high
 * Behavior: Ask the player to confirm starting a new game.
 * Evidence: func_019860 calls this prompt. Text 0x1680 asks about a new game and
 *   func_0140E0 pairs it with OK (0x173C) and Cancel (0x1649).
 * Scope: SCES_550.19, FRONTEND.REL + 0x01A860
 */
int func_01F778(int);
void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);

void func_0196E8(void)
{
    int a = func_01F778(0x1680);
    int b = func_01F778(0x173C);
    int c = func_01F778(0x1649);

    func_0140E0(3, (const char *)a, (const char *)b, (const char *)c);
}
