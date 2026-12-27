/* RAC5 role
 * Symbol: func_1C5760
 * Name: ResetPowerPair
 * Kind: descriptive
 * Subsystem: Initialization
 * Confidence: medium
 * Behavior: Clears three fields, sets the next float to one and writes two
 *   powers.
 * Evidence: Both powf calls use the same frame ratio. The receiving system is
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1C6CD0
 */

extern char D_003B3428[];
extern float D_003B3438;
extern float D_003B343C;

float powf(float x, float y);

void func_1C5760(void *a0, unsigned int a1)
{
    char *b;
    float *q0;
    float *q1;

    if (a1 != 0xFFFF) {
        return;
    }
    if (a0 == 0) {
        return;
    }
    b = D_003B3428;
    *(int *)b = 0;
    *(int *)(b + 4) = 0;
    *(int *)(b + 8) = 0;
    *(float *)(b + 0xC) = 1.0f;
    q0 = &D_003B3438;
    q1 = &D_003B343C;
    *q0 = powf(0.019999999552965164f, 30.0f * (1.0f / 25.0f));
    *q1 = powf(0.03999999910593033f, 30.0f * (1.0f / 25.0f));
}
