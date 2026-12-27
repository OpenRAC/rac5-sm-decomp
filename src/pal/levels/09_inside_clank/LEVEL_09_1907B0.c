/* RAC5 role
 * Symbol: func_1907B0
 * Name: SettleRotorDoor
 * Kind: descriptive
 * Subsystem: Level objects / Doors
 * Confidence: medium
 * Behavior: Reduces the stored value toward 0.108 by 0.012, or about 0.06 near vertical.
 *   Returns success once it can align the basis.
 * Evidence: UpdateRotorDoor calls this routine. The absolute Y component must be within
 *   0.01 of one at the floor. The routine copies the reference up vector and rebuilds the
 *   first axis by a cross product.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x191C48
 */
extern float D_00201A88[];
extern float fabsf(float x);

static __inline__ int Near_1AD0F0(float a, float b, float eps)
{
    return fabsf(a - b) <= eps;
}

static __inline__ void Copy3_1AD0F0(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void Cross3_1AD0F0(float *o, float *a, float *b)
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

int func_1907B0(char *a0, char *a1)
{
    char *st;
    float up;
    float step;

    st = *(char **)(a0 + 0x58);
    up = fabsf(*(float *)(a1 + 0x14));
    step = 0.012f;
    if (up > 0.9f) {
        step = 0.060000002f;
    }
    *(float *)(st + 0x18) = *(float *)(st + 0x18) - step;
    if (*(float *)(st + 0x18) < 0.108f) {
        *(float *)(st + 0x18) = 0.108f;
    }
    if ((unsigned char)Near_1AD0F0(*(float *)(st + 0x18), 0.108f, 1.0e-5f) && (unsigned char)Near_1AD0F0(up, 1.0f, 0.01f)) {
        Copy3_1AD0F0((float *)(a1 + 0x10), D_00201A88);
        Cross3_1AD0F0((float *)a1, D_00201A88, (float *)(a1 + 0x20));
        return 1;
    }
    return 0;
}
