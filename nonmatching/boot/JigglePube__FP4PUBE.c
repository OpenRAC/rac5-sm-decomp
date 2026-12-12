/* JigglePube__FP4PUBE - 0x01E80730, 636 bytes, then one zero alignment word.
   Draws a common random drift for x and y, then for each point adds the drift plus a small
   per-point random jitter, truncated through short; strands under twelve points jitter by
   [-0.5, 1.5), longer ones by [-0.25, 0.75). Both random draws precede the x store.
   Measured 12 December 2026 (-O2 -G0 -mno-check-zero-division): all 636 body bytes are
   exact on gnu-ee-trial with either ps2eeas or r5900-mfc1. Each loop
   declares its own counter and jitter values; sharing them across the loops swaps registers. The pinned GNU
   assembler adds one nop per mfc1 (652 bytes).
   Rebuilt tools; unaccepted witness. */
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
