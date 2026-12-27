/* RAC5 role
 * Symbol: func_1633E0
 * Name: UpdateFlingerArmTint
 * Kind: descriptive
 * Subsystem: Objects / Update
 * Confidence: high
 * Behavior: Adds 4/75 to the arm blend and raises any result below one to one. Updates
 *   the white tint and requests state one at exactly one.
 * Evidence: BotFlingerArm calls this step. The color endpoints differ only in alpha and
 *   the comparison leaves values above one intact.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x164700
 */
int func_12CE88(unsigned int a0, unsigned int a1, float t);
void func_163018(char *obj, unsigned char kind, int flag);

void func_1633E0(char *obj)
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
    *(int *)(obj + 0x68) = func_12CE88(0x00FFFFFF, 0x88FFFFFF, v);
    if (*(float *)(p + 0x60) == one) {
        func_163018(obj, *(unsigned char *)(obj + 0x45), 1);
    }
}
