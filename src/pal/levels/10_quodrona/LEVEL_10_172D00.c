/* RAC5 role
 * Symbol: func_172D00
 * Name: SetAmmoPickupState
 * Kind: descriptive
 * Subsystem: Objects / GiantClankAmmo
 * Confidence: medium
 * Behavior: Changes the ammo pickup state and, for state two, saves a start point and a
 *   destination four units above the linked object's height. Sets the travel timer to 25
 *   frames.
 * Evidence: UpdateGiantClankAmmo follows a curve between these points. Only the
 *   destination height changes.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x174050
 */
void func_172D00(char *a0, unsigned char a1)
{
    char *p;
    float *s;
    float *d1;
    float *d2;

    p = *(char **)(a0 + 0x58);
    if (a1 == 2) {
        s = (float *)(a0 + 0x30);
        d1 = (float *)(p + 0x4);
        d2 = (float *)(p + 0x10);
        d1[0] = s[0];
        d1[1] = s[1];
        d1[2] = s[2];
        d2[0] = d1[0];
        d2[1] = d1[1];
        d2[2] = d1[2];
        *(float *)(p + 0x14) = *(float *)(*(char **)p + 0x34) + 4.0f;
        *(float *)(a0 + 0x70) = 25.0f;
    }
    *(unsigned char *)(a0 + 0x45) = a1;
}
