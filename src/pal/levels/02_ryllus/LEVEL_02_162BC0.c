/* RAC5 role
 * Symbol: func_162BC0
 * Name: TimeTriggerOccupancy
 * Kind: descriptive
 * Subsystem: Objects / Update
 * Confidence: high
 * Behavior: Counts updates inside the volume and latches after more than 125. Leaving
 *   clears the latch without resetting a partial count.
 * Evidence: The volume test gates both paths. Only the threshold branch clears the
 *   accumulated time.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x163EF8
 */
char *func_01ACB0(void);
struct TriggerVolume;
extern int func_08B060(const struct TriggerVolume *volume, const float *point);

void func_162BC0(char *a0)
{
    char *s0;
    char *r;
    float f;

    s0 = *(char **)(a0 + 0x54);
    if (*(int *)(s0 + 0x10) == 0) {
        return;
    }
    if (*(unsigned char *)(s0 + 0x18) != 0) {
        r = func_01ACB0();
        if (func_08B060((const struct TriggerVolume *)(*(int *)(s0 + 0x10)), (const float *)r) == 0) {
            *(unsigned char *)(s0 + 0x18) = 0;
            return;
        }
    }
    if (*(unsigned char *)(s0 + 0x18) == 0) {
        r = func_01ACB0();
        if (func_08B060((const struct TriggerVolume *)(*(int *)(s0 + 0x10)), (const float *)r) != 0) {
            f = *(float *)(s0 + 0x14) + 1.0f;
            *(float *)(s0 + 0x14) = f;
            if (125.0f < f) {
                *(int *)(s0 + 0x14) = 0;
                *(unsigned char *)(s0 + 0x18) = 1;
            }
        }
    }
}
