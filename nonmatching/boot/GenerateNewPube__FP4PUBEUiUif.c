/* GenerateNewPube__FP4PUBEUiUif - 0x01E80478, observed body 692 bytes (jr ra + delay slot)
   followed by one zero alignment word (696-byte next-label interval).
   Builds a random strand: clamps the length to 35 and rounds it up to the next multiple of
   four, stores it and the float argument, picks a random start point and heading, then walks
   the points with step 3, turning sharply every `kink` points and drifting slightly otherwise,
   truncating each coordinate through short. Unused tail points are parked at (255, 208, 0).
   Measured 12 December 2026 (gnu-ee-trial, -O2 -G0 -mno-check-zero-division, ps2eeas):
   171 of 173 words. No matching credit. Holding the turn in a local and adding it once
   after the branch restores the order of the three hoisted loop constants.
   Remaining: before the cosf call, retail copies the angle argument and then advances the
   counter in the delay slot; here the two instructions are swapped. About 330 source forms
   leave it unchanged.
   Reopen with evidence for the counter's type or for how the angle reaches the call. */
typedef struct { float x, y, z; } VEC3;
typedef struct { unsigned int count; float f4; char pad[8]; VEC3 pts[40]; } PUBE;
extern int rand(void);
extern float cosf(float);
extern float sinf(float);

void GenerateNewPube__FP4PUBEUiUif(PUBE *p, unsigned int kink, unsigned int len, float f) {

    unsigned int x, y;
    unsigned int i;
    unsigned int j;
    float angle;

    if (len > 35) len = 35;
    len = len + 4 - len % 4;
    p->count = len;
    p->f4 = f;
    x = rand() % 480 + 16;
    y = rand() % 384 + 16;
    angle = (float)(rand() % 628) / 100.0f;
    p->pts[0].x = x;
    p->pts[0].y = y;
    for (i = 1; i < len; i++) {
        float turn;

        if (i % kink == 0) {
            turn = (float)(rand() % 628) / 400.0f;
        } else {
            turn = (float)(rand() % 628) / 10000.0f - 0.0628f;
        }
        angle += turn;
        p->pts[i].x = (short)(p->pts[i - 1].x + cosf(angle) * 3.0f);
        p->pts[i].y = (short)(p->pts[i - 1].y + sinf(angle) * 3.0f);
    }
    for (j = len; j < 40; j++) {
        p->pts[j].x = 255.0f;
        p->pts[j].y = 208.0f;
        p->pts[j].z = 0.0f;
    }
}
