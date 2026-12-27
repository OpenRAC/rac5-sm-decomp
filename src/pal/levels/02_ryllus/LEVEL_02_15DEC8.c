/* RAC5 role
 * Symbol: func_15DEC8
 * Name: ApplyBotFlingerPush
 * Kind: inferred
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Adds 0.06 times the Bot Flinger axis to the player motion vector. Returns
 *   the launcher to state zero when the player is low enough.
 * Evidence: UpdateBotFlinger supplies the object. The height test compares player Y
 *   minus 0.1 with the launcher height.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x15F200
 */
extern unsigned char D_0024C650[];
extern void func_068A00(unsigned char *g);
extern void func_15D640(unsigned char *o, int a1);

void func_15DEC8(unsigned char *o)
{
    unsigned char *g = D_0024C650;
    float *pa;
    float *pv;

    pa = (float *)(g + 0xAA4);
    pv = (float *)(o + 0x20);
    *(float *)(g + 0xAA4) = *(float *)(g + 0xAA4) + pv[0] * (3.0f / 50.0f);
    pa[1] = pa[1] + pv[1] * (3.0f / 50.0f);
    pa[2] = pa[2] + pv[2] * (3.0f / 50.0f);
    func_068A00(g);
    if (*(float *)(g + 0x34) - 0.10000000149011612f < *(float *)(o + 0x34)) {
        func_15D640(o, 0);
    }
}
