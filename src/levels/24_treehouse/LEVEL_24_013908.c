/* RAC5 role
 * Symbol: func_013908
 * Name: ReadStickDirection
 * Kind: descriptive
 * Subsystem: Input / Analog stick
 * Confidence: high
 * Behavior: Reads both axes of a pad's analog stick, writes the unit
 *   direction on the ground plane and returns the magnitude limited to 1.
 *   Writes a zero vector when both axes are zero.
 * Evidence: func_081118 returns the pad record and func_030580 applies the
 *   dead zone to each byte. The X axis is negated. A direction that is nearly
 *   zero is left without normalization.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x013908; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x013908 */
struct Pad {
    char pad_00[9];
    unsigned char b_09;
};

extern float sqrtf(float x);
extern char *func_081118(int mask);
extern unsigned int func_081478(char *record);
extern float func_030580(long value);

float func_013908(float *out, unsigned short idx)
{
    struct Pad *pad;
    float mag;
    float vy;
    float y;
    float x;
    float len2;
    float inv;

    pad = (struct Pad *)func_081118(idx);
    mag = 0.0f;
    vy = 0.0f;
    x = func_030580((int)func_081478((char *)pad));
    y = func_030580(pad->b_09);
    if (x != mag || y != mag) {
        mag = sqrtf(x * x + y * y);
        if (mag > 1.0f) {
            mag = 1.0f;
        }
        out[0] = -x;
        out[1] = vy;
        out[2] = y;
        len2 = out[0] * out[0] + out[1] * out[1] + out[2] * out[2];
        if (len2 < 2.384185791015625e-07f) {
            return mag;
        }
        inv = 1.0f / sqrtf(len2);
        out[0] = out[0] * inv;
        out[1] = out[1] * inv;
        out[2] = out[2] * inv;
    } else {
        out[0] = mag;
        out[1] = mag;
        out[2] = mag;
    }
    return mag;
}
