/* USA LEVEL_01:123560, 552-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 540
 * bytes, 53 of 138 words; first difference +0xD4. No matching credit.
 * Remaining issue: blocker 09 mixed padding. Retail places two nops before
 * the division and none before the square root; the root also stays out of
 * the register of the 0.5 constant. The divpad route pads both (42 words).
 * Reopen when a padding rule for blocker 09 is qualified.
 */
float sqrtf(float x);

void func_123560(float *q, float *m)
{
    float trace = m[0] + m[5] + m[10];
    float dx = m[0] - m[5] - m[10];
    float dy = m[5] - m[0] - m[10];
    float dz = m[10] - m[0] - m[5];
    float best = trace;
    int which = 0;
    float root;
    float scale;

    if (best < dx) {
        best = dx;
        which = 1;
    }
    if (best < dy) {
        best = dy;
        which = 2;
    }
    if (best < dz) {
        best = dz;
        which = 3;
    }
    root = sqrtf(best + 1.0f) * 0.5f;
    scale = 0.25f / root;
    switch (which) {
    case 0:
        q[3] = root;
        q[0] = (m[6] - m[9]) * scale;
        q[1] = (m[8] - m[2]) * scale;
        q[2] = (m[1] - m[4]) * scale;
        break;
    case 1:
        q[0] = root;
        q[3] = (m[6] - m[9]) * scale;
        q[1] = (m[1] + m[4]) * scale;
        q[2] = (m[8] + m[2]) * scale;
        break;
    case 2:
        q[1] = root;
        q[3] = (m[8] - m[2]) * scale;
        q[0] = (m[1] + m[4]) * scale;
        q[2] = (m[6] + m[9]) * scale;
        break;
    case 3:
        q[2] = root;
        q[3] = (m[1] - m[4]) * scale;
        q[0] = (m[8] + m[2]) * scale;
        q[1] = (m[6] + m[9]) * scale;
        break;
    }
}
