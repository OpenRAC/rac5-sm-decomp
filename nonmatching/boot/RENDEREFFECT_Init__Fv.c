/* USA SCUS_976.15 boot, RENDEREFFECT_Init__Fv at 0x01E7D200.
 * Observed body: 588 bytes, followed by one zero padding word inside the
 * 592-byte interval. Reconstructed from the retail program. Measured
 * 29 November 2026: not exact. Default pinned route, -O2 -G0: 588 compiled
 * bytes (same size as retail), 87 of 147 words equal in position. After
 * independent SN linking: pinned 415 of 588 bytes equal, first difference at
 * byte 32; gnu-ee-trial 444 of 588, first difference at byte 208. Remaining
 * differences:
 * (1) retail hoists the whole unsigned-to-float prefix of the outer counter
 * (shift, and, or) out of the inner loop into a saved register, the compiled
 * body hoists only the shift; (2) the sqrt/zero select is laid out with one
 * extra branch and the zero is loaded after the join, and the frame saves of
 * f20-f23 are scheduled earlier than retail.
 *
 * Clears the swirl, full-screen bloom and colour-multiply flags; on the first
 * call it fills a 128-entry sine table (step 2*pi/128) and a 49x35 byte table
 * of clamped distances from (24, 17) with the vertical axis weighted by 2,
 * scaled by the float at 0x01EF1090; it then marks the tables ready and always
 * calls RENDEREFFECT_Reset. Same table idiom as the accepted
 * MCPTRANS_Fade_Init__Fv. Unnamed globals use address names.
 * Source shape that mattered: the loop pass (-dL dump) hoists a constant only
 * when its lifetime is long or the loop is small (62 real insns here, the
 * 17.0 and 0.1 loads had lifetime 1 and were refused). Assigning 2.0, 24.0
 * and 17.0 to locals at the top of the inner body gives them a long lifetime,
 * so all four constants end up in saved registers as in retail (0.1 follows
 * in the second loop pass) while 1.0 and 0.0 stay in the loop. Naming 0.1 too
 * also hoists 1.0 and 0.0 (too many). Tried in addition: literal or named
 * constants at function scope (hoists 1.0, 0.0 and the loop-bound 49),
 * ternary and if forms of the clamps, store index forms, merged expression
 * forms of the distance.
 * Reopen with a form where the shift of the outer counter is already moved by
 * the first loop pass (needs the first-pass inner loop at 58 real insns or
 * fewer) while 1.0, 0.0 and 49 stay unmoved in the second pass (needs 56 or
 * more), or with evidence of the original compiler's loop-motion threshold.
 */
extern float sinf(float);
extern float sqrtf(float);
extern void RENDEREFFECT_Reset__Fv(void);

extern unsigned char g_RENDEREFFECT_COLORMUL_Enable;
extern unsigned char g_RENDEREFFECT_BLOOM_bFullScreen;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern unsigned char D_01EF1094;
extern float D_01EF1090;
extern float D_01F74758[128];
extern unsigned char D_01F740A0[];

void RENDEREFFECT_Init__Fv(void)
{
    unsigned int k;
    unsigned int i;
    unsigned int j;
    float phase;

    g_RENDEREFFECT_SWIRLY_Active = 0;
    g_RENDEREFFECT_BLOOM_bFullScreen = 0;
    g_RENDEREFFECT_COLORMUL_Enable = 0;
    if (!D_01EF1094) {
    phase = 0.0f;
    for (k = 0; k < 0x80; k++) {
        D_01F74758[k] = sinf(phase);
        phase += 0.0490873866f;
    }
    for (i = 0; i < 0x31; i++) {
        for (j = 0; j < 0x23; j++) {
            float d, dy, r;
            unsigned int v;
            float s;
            float a;
            float b;
            s = 2.0f;
            a = 24.0f;
            b = 17.0f;
            d = (float)i - a;
            d = d * d;
            dy = (float)j - b;
            dy = dy * dy;
            dy = dy * s;
            d = d + dy;
            r = d > 0.1f ? sqrtf(d) : 0.0f;
            r = r - 1.0f;
            if (r < 0.0f) {
                r = 0.0f;
            }
            v = (unsigned int)(r * D_01EF1090);
            D_01F740A0[j * 0x31 + i] = v < 0x100 ? v : 0xFF;
        }
    }
    D_01EF1094 = 1;
    }
    RENDEREFFECT_Reset__Fv();
}
