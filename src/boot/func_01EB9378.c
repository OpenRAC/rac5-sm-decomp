/* RAC5 role
 * Symbol: func_01EB9378
 * Name: TransformEightRotated
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Transforms eight complex samples in place after an extra
 *   rotation of the inputs. It uses the weights at the indexes 1, 4 and 5 and
 *   leaves the results in bit-reversed order.
 * Evidence: The two routines that finish blocks of 64 values call this
 *   address for every block of the second kind, next to the plain version at
 *   0x01EB91C0. The structure is that of the same routine in the public Ooura
 *   FFT package.
 * Scope: SCUS_976.15, BOOT 0x01EB9378, one placement
 */

/* USA boot 0x01EB9378, 560 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
void func_01EB9378(float *samples, const float *weights)
{
    float diagonal, weight_r, weight_i;
    float a_r, a_i, b_r, b_i;
    float in0_r, in0_i, in1_r, in1_i, in2_r, in2_i, in3_r, in3_i;
    float in4_r, in4_i, in5_r, in5_i, in6_r, in6_i, in7_r, in7_i;

    diagonal = weights[1];
    weight_r = weights[4];
    weight_i = weights[5];

    in0_r = samples[0] - samples[9];
    in0_i = samples[1] + samples[8];
    in1_r = samples[0] + samples[9];
    in1_i = samples[1] - samples[8];
    a_r = samples[4] - samples[13];
    a_i = samples[5] + samples[12];
    in2_r = diagonal * (a_r - a_i);
    in2_i = diagonal * (a_i + a_r);
    a_r = samples[4] + samples[13];
    a_i = samples[5] - samples[12];
    in3_r = diagonal * (a_r - a_i);
    in3_i = diagonal * (a_i + a_r);
    a_r = samples[2] - samples[11];
    a_i = samples[3] + samples[10];
    in4_r = weight_r * a_r - weight_i * a_i;
    in4_i = weight_r * a_i + weight_i * a_r;
    a_r = samples[2] + samples[11];
    a_i = samples[3] - samples[10];
    in5_r = weight_i * a_r - weight_r * a_i;
    in5_i = weight_i * a_i + weight_r * a_r;
    a_r = samples[6] - samples[15];
    a_i = samples[7] + samples[14];
    in6_r = weight_i * a_r - weight_r * a_i;
    in6_i = weight_i * a_i + weight_r * a_r;
    a_r = samples[6] + samples[15];
    a_i = samples[7] - samples[14];
    in7_r = weight_r * a_r - weight_i * a_i;
    in7_i = weight_r * a_i + weight_i * a_r;

    a_r = in0_r + in2_r;
    a_i = in0_i + in2_i;
    b_r = in4_r + in6_r;
    b_i = in4_i + in6_i;
    samples[0] = a_r + b_r;
    samples[1] = a_i + b_i;
    samples[2] = a_r - b_r;
    samples[3] = a_i - b_i;
    a_r = in0_r - in2_r;
    a_i = in0_i - in2_i;
    b_r = in4_r - in6_r;
    b_i = in4_i - in6_i;
    samples[4] = a_r - b_i;
    samples[5] = a_i + b_r;
    samples[6] = a_r + b_i;
    samples[7] = a_i - b_r;
    a_r = in1_r - in3_i;
    a_i = in1_i + in3_r;
    b_r = in5_r - in7_r;
    b_i = in5_i - in7_i;
    samples[8] = a_r + b_r;
    samples[9] = a_i + b_i;
    samples[10] = a_r - b_r;
    samples[11] = a_i - b_i;
    a_r = in1_r + in3_i;
    a_i = in1_i - in3_r;
    b_r = in5_r + in7_r;
    b_i = in5_i + in7_i;
    samples[12] = a_r - b_i;
    samples[13] = a_i + b_r;
    samples[14] = a_r + b_i;
    samples[15] = a_i - b_r;
}
