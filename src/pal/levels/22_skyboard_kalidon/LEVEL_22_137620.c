/* RAC5 role
 * Symbol: func_137620
 * Name: ResetPowerPair
 * Kind: descriptive
 * Subsystem: Initialization
 * Confidence: medium
 * Behavior: Clears three fields, sets the next float to one and writes two
 *   powers.
 * Evidence: Both powf calls use the same frame ratio. The receiving system is
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x1388B0
 */

extern char D_002E8088[];
extern float D_002E8098;
extern float D_002E809C;

float powf(float x, float y);

void func_137620(void *a0, unsigned int a1)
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
    b = D_002E8088;
    *(int *)b = 0;
    *(int *)(b + 4) = 0;
    *(int *)(b + 8) = 0;
    *(float *)(b + 0xC) = 1.0f;
    q0 = &D_002E8098;
    q1 = &D_002E809C;
    *q0 = powf(0.019999999552965164f, 30.0f * (1.0f / 25.0f));
    *q1 = powf(0.03999999910593033f, 30.0f * (1.0f / 25.0f));
}
