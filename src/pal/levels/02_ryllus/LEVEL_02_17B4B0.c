/* RAC5 role
 * Symbol: func_17B4B0
 * Name: LowerLinkedObject
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Lowers the linked object by 0.02 per update. Clamps it to the owner height
 *   and selects state one once it would pass below.
 * Evidence: The comparison uses both Y coordinates and writes the state byte on the
 *   owner.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x17C830
 */
void func_17B4B0(void *a0)
{
    void *v1 = *(void **)((char *)a0 + 0x54);
    float f1 = (1.0f / 50.0f);
    void *v0 = *(void **)((char *)v1 + 0x0);
    float f0 = *(float *)((char *)v0 + 0x34);

    f0 = f0 - f1;
    *(float *)((char *)v0 + 0x34) = f0;

    v1 = *(void **)((char *)v1 + 0x0);
    f1 = *(float *)((char *)a0 + 0x34);
    f0 = *(float *)((char *)v1 + 0x34);
    if (f0 < f1) {
        *(float *)((char *)v1 + 0x34) = f1;
        *(unsigned char *)((char *)a0 + 0x45) = 1;
    }
}
