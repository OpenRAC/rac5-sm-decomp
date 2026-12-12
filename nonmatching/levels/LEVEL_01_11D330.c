/* USA LEVEL_01:11D330, 512-byte candidate; measured 11 December 2026.
 * Profile gnu-ee-trial-divpad, assembler gnu-ee-trial; options: default.
 * Compiled 512 bytes, 40 of 128 words; first difference +0x10. No matching
 * credit. The pinned and gnu-ee-trial routes lack the two nops before the
 * division (blocker 09); 19 of 128 words.
 * Remaining issue: the squared length takes a later floating-point register
 * than retail and the two third axis components take earlier ones, after
 * which the output is scheduled in another order.
 * Reopen with a form that changes the allocation priority of the length.
 */
extern float fabsf(float);

static __inline__ float Clamp(float v, float limit)
{
    float value = (v - limit) + fabsf(limit + v);
    float twice = limit + limit;
    return ((value + twice) - fabsf(twice - value)) * 0.25f;
}

float func_11D330(float *out, float *o, float *ext, float *d1, float *d2, float *d3, float *q)
{
    float len = d1[0] * d1[0] + d1[1] * d1[1] + d1[2] * d1[2];
    float inv = 1.0f / len;
    float vx = q[0] - o[0];
    float vy = q[1] - o[1];
    float vz = q[2] - o[2];
    float a = (vx * d1[0] + vy * d1[1] + vz * d1[2]) * inv;
    float b = (vx * d2[0] + vy * d2[1] + vz * d2[2]) * inv;
    float c = (vx * d3[0] + vy * d3[1] + vz * d3[2]) * inv;
    float ca = Clamp(a, ext[0]);
    float cb = Clamp(b, ext[1]);
    float cc = Clamp(c, ext[2]);
    float x = o[0] + d1[0] * ca + d2[0] * cb + d3[0] * cc;
    float y = o[1] + d1[1] * ca + d2[1] * cb + d3[1] * cc;
    float z = o[2] + d1[2] * ca + d2[2] * cb + d3[2] * cc;

    out[0] = x;
    out[1] = y;
    out[2] = z;
    return ((ca - a) * (ca - a) + (cb - b) * (cb - b) + (cc - c) * (cc - c)) * len;
}
