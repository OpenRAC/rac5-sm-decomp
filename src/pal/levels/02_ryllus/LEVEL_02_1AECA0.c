/* RAC5 role
 * Symbol: func_1AECA0
 * Name: CheckReturnTrigger
 * Kind: descriptive
 * Subsystem: Objects / Update
 * Confidence: medium
 * Behavior: Starts state one with a 25-frame timer on entry into the second volume.
 *   Otherwise returns to state zero if the player check fails.
 * Evidence: The volume is optional. A hit returns immediately before the fallback check
 *   used by the prompt handler.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1B0168
 */
extern char *func_01ACB0(void);
struct TriggerVolume;
extern int func_08B060(const struct TriggerVolume *volume, const float *point);
extern int func_03D480(char *a0);
extern char D_0024C650[];

void func_1AECA0(char *a0)
{
    char *rec;

    rec = *(char **)(a0 + 0x54);
    if (*(void **)(rec + 0xC) != 0) {
        if (func_08B060((const struct TriggerVolume *)(*(void **)(rec + 0xC)), (const float *)(func_01ACB0())) != 0) {
            *(unsigned char *)(a0 + 0x45) = 1;
            *(float *)(a0 + 0x70) = 25.0f;
            return;
        }
    }
    if ((unsigned char)func_03D480(D_0024C650) == 0) {
        *(unsigned char *)(a0 + 0x45) = 0;
    }
}
