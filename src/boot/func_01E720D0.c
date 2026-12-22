/* RAC5 role
 * Symbol: func_01E720D0
 * Name: RandomVectorInBox
 * Kind: descriptive
 * Subsystem: Particles / Random values
 * Confidence: high
 * Behavior: Writes three random values. Each lies between minus and plus the
 *   matching component of the input vector.
 * Evidence: SkyboardTransExhaust_EmitParticles__FiUiUiff calls this body. rand
 *   supplies the values, scaled by 2 to the power of -31.
 * Scope: SCUS_976.15, BOOT 0x01E720D0, one placement
 */

/* USA boot 0x01E720D0, 208 bytes. Same body as the accepted
 * src/levels/shared/LEVEL_01_10C220.c.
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
