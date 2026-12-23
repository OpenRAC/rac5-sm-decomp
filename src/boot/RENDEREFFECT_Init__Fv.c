/* RAC5 role
 * Symbol: RENDEREFFECT_Init__Fv
 * Name: RENDEREFFECT_Init
 * Kind: recovered
 * Subsystem: Graphics / Screen effects
 * Confidence: high
 * Behavior: Clears the swirl, full-screen bloom and colour-multiply
 *   switches. On the first call it fills a 128-entry sine table over one full
 *   turn and a 49 by 35 byte table of distances from the point (24, 17), with
 *   the vertical distance weighted by two, scaled by D_01EF1090 and limited to
 *   255. It then calls RENDEREFFECT_Reset.
 * Evidence: The boot symbol table names this address and the three switches;
 *   D_01EF1094 guards the table construction and is set at the end. What reads
 *   D_01F740A0 is not shown by this code.
 * Scope: SCUS_976.15, BOOT 0x01E7D200, one placement
 */

/* USA boot 0x01E7D200, 588 bytes. */
extern float sinf(float x);
extern float sqrtf(float x);
extern void RENDEREFFECT_Reset__Fv(void);

extern unsigned char g_RENDEREFFECT_COLORMUL_Enable;
extern unsigned char g_RENDEREFFECT_BLOOM_bFullScreen;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern unsigned char D_01EF1094;
extern float D_01EF1090;
extern float D_01F74758[128];
extern unsigned char D_01F740A0[35][49];

void RENDEREFFECT_Init__Fv(void)
{
    unsigned int step;
    unsigned int column;
    unsigned int row;
    unsigned int value;
    float angle;
    float aspect;
    float x;
    float y;
    float distance;
    float length;

    g_RENDEREFFECT_SWIRLY_Active = 0;
    g_RENDEREFFECT_BLOOM_bFullScreen = 0;
    g_RENDEREFFECT_COLORMUL_Enable = 0;
    if (!D_01EF1094) {
        angle = 0.0f;
        for (step = 0; step < 128; step++) {
            D_01F74758[step] = sinf(angle);
            angle += 0.0490873866f;
        }
        aspect = 2.0f;
        for (column = 0; column < 49; column++) {
            for (row = 0; row < 35; row++) {
                x = (float)column - 24.0f;
                x *= x;
                y = (float)row - 17.0f;
                y *= y;
                distance = x + y * aspect;
                length = 0.0f;
                if (distance > 0.1f)
                    length = sqrtf(distance);
                length -= 1.0f;
                if (length < 0.0f)
                    length = 0.0f;
                value = (unsigned int)(length * D_01EF1090);
                D_01F740A0[row][column] = value < 256 ? value : 255;
            }
        }
        D_01EF1094 = 1;
    }
    RENDEREFFECT_Reset__Fv();
}
