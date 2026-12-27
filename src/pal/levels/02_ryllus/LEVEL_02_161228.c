/* RAC5 role
 * Symbol: func_161228
 * Name: UpdateFlingerArmTint
 * Kind: descriptive
 * Subsystem: Objects / Update
 * Confidence: high
 * Behavior: Adds 4/75 to the arm blend and raises any result below one to one. Updates
 *   the white tint and requests state one at exactly one.
 * Evidence: BotFlingerArm calls this step. The color endpoints differ only in alpha and
 *   the comparison leaves values above one intact.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x162560
 */
int func_127300(unsigned int a0, unsigned int a1, float t);
void func_160E60(char *obj, unsigned char kind, int flag);

void func_161228(char *obj)
{
    char *p;
    float tmp;
    float one;
    float *src;
    float v;

    p = *(char **)(obj + 0x58);
    *(float *)(p + 0x60) = *(float *)(p + 0x60) + (4.0f / 75.0f);
    one = 1.0f;
    tmp = one;
    if (*(float *)(p + 0x60) < one) {
        src = &tmp;
    } else {
        src = (float *)(p + 0x60);
    }
    v = *src;
    *(float *)(p + 0x60) = v;
    *(int *)(obj + 0x68) = func_127300(0x00FFFFFF, 0x88FFFFFF, v);
    if (*(float *)(p + 0x60) == one) {
        func_160E60(obj, *(unsigned char *)(obj + 0x45), 1);
    }
}
