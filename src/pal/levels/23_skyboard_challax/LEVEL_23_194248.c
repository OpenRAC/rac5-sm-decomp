/* RAC5 role
 * Symbol: func_194248
 * Name: ResetPowerPair
 * Kind: descriptive
 * Subsystem: Initialization
 * Confidence: medium
 * Behavior: Clears three fields, sets the next float to one and writes two
 *   powers.
 * Evidence: Both powf calls use the same frame ratio. The receiving system is
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x195658
 */

extern char D_00366370[];
extern float D_00366380;
extern float D_00366384;

float powf(float x, float y);

void func_194248(void *a0, unsigned int a1)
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
    b = D_00366370;
    *(int *)b = 0;
    *(int *)(b + 4) = 0;
    *(int *)(b + 8) = 0;
    *(float *)(b + 0xC) = 1.0f;
    q0 = &D_00366380;
    q1 = &D_00366384;
    *q0 = powf(0.019999999552965164f, 30.0f * (1.0f / 25.0f));
    *q1 = powf(0.03999999910593033f, 30.0f * (1.0f / 25.0f));
}
