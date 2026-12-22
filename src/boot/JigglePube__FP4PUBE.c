/* RAC5 role
 * Symbol: JigglePube__FP4PUBE
 * Name: JigglePube
 * Kind: recovered
 * Subsystem: Graphics / Strands
 * Confidence: high
 * Behavior: Moves every point of a strand by a common random drift plus a small
 *   random jitter of its own, truncating each step through a short. Strands of
 *   fewer than twelve points use a jitter from -0.5 to 1.5, longer ones from
 *   -0.25 to 0.75.
 * Evidence: The boot symbol table names this address. All random values come
 *   from rand, reduced modulo 1000. What the strands draw is not established
 *   here.
 * Scope: SCUS_976.15, BOOT 0x01E80730, one placement
 */

/* USA boot 0x01E80730, 636 bytes. Each loop declares its own counter and
 * jitter values.
 */
typedef struct { float x, y, z; } VEC3;
typedef struct { unsigned int count; float f4; char pad[8]; VEC3 pts[40]; } PUBE;
extern int rand(void);

void JigglePube__FP4PUBE(PUBE *p)
{
    float dx, dy;

    dx = (float)((rand() >> 4) % 1000) / 500.0f - 0.9f;
    dy = (float)((rand() >> 4) % 1000) / 500.0f - 0.9f;
    if (p->count < 12) {
        unsigned int i;

        for (i = 0; i < p->count; i++) {
            float jx, jy;

            jx = (float)((rand() >> 4) % 1000) / 500.0f - 0.5f;
            jy = (float)((rand() >> 4) % 1000) / 500.0f - 0.5f;
            p->pts[i].x += (short)(dx + jx);
            p->pts[i].y += (short)(dy + jy);
        }
    } else {
        unsigned int i;

        for (i = 0; i < p->count; i++) {
            float jx, jy;

            jx = (float)((rand() >> 4) % 1000) / 1000.0f - 0.25f;
            jy = (float)((rand() >> 4) % 1000) / 1000.0f - 0.25f;
            p->pts[i].x += (short)(dx + jx);
            p->pts[i].y += (short)(dy + jy);
        }
    }
}
