/*
 * USA boot [0x01E720D0, 0x01E721A0). The body comes from the accepted
 * src/levels/shared/LEVEL_01_10C220.c with its boot entry name. gnu-ee-trial at
 * -O2 -G0 reproduces all 208 bytes in an isolated SN link. The default
 * compiler differs by seven prologue words starting at +0x04.
 * Complete boot verification with the per-source route is pending.
 */
extern int rand(void);

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;
    return lo + range * ((float)rand() * 4.656612873077393e-10f);
}

void func_01E720D0(float *out, float *in)
{
    out[0] = RandRange(-in[0], in[0]);
    out[1] = RandRange(-in[1], in[1]);
    out[2] = RandRange(-in[2], in[2]);
}
