/* SCUS_976.15 boot, 0x01EB6580..0x01EB6D80.
 * Forward radix-four stage of the real transform. The quarter span is measured
 * in floats. The twiddle table supplies weights for paired and mirrored bins.
 * Isolated pinned GNU compile and SN link at -O2 -G0 emit 2064 of 2048 bytes.
 * The first difference is +0x00 at frame setup. The 144-byte frame preserves
 * more integer registers and fewer float registers than the 160-byte frame.
 * Reopen with an address-walk formulation that preserves the intertwined
 * forward and mirrored butterfly lifetimes and compare saved-register masks.
 */
#define SUM_IMAG(first, third) ((first) + (third))
#define DIFF_IMAG(first, third) ((first) - (third))
#define SUM_EVEN(first, second) ((first) + (second))
#define DIFF_EVEN(first, second) ((first) - (second))
#define REAL_ONE(real, imag) ((real) - (imag))
#define REAL_THREE(real, imag) ((real) + (imag))

#define BUTTERFLY(index, oneReal, oneImag, threeReal, threeImag)                \
    const int k = (index);                                                     \
    float r02 = samples[k] + samples[k + twice];                              \
    float i02 = SUM_IMAG(samples[k + 1], samples[k + twice + 1]);               \
    float r13 = samples[k + stride] + samples[k + thrice];                     \
    float i13 = samples[k + stride + 1] + samples[k + thrice + 1];             \
    float rd02 = samples[k] - samples[k + twice];                             \
    float id02 = DIFF_IMAG(samples[k + 1], samples[k + twice + 1]);             \
    float rd13 = samples[k + stride] - samples[k + thrice];                    \
    float id13 = samples[k + stride + 1] - samples[k + thrice + 1];             \
    float oneReal = REAL_ONE(rd02, id13);                                      \
    float oneImag = id02 + rd13;                                               \
    float threeReal = REAL_THREE(rd02, id13);                                   \
    float threeImag = id02 - rd13;                                             \
    samples[k] = r02 + r13;                                                    \
    samples[k + 1] = SUM_EVEN(i02, i13);                                       \
    samples[k + stride] = r02 - r13;                                           \
    samples[k + stride + 1] = DIFF_EVEN(i02, i13)

#define ROTATE(index, c1, s1, c3, s3)                                         \
    do {                                                                      \
        BUTTERFLY(index, r1, i1, r3, i3);                                       \
        samples[k + twice] = (c1) * r1 - (s1) * i1;                            \
        samples[k + twice + 1] = (c1) * i1 + (s1) * r1;                        \
        samples[k + thrice] = (c3) * r3 + (s3) * i3;                           \
        samples[k + thrice + 1] = (c3) * i3 - (s3) * r3;                       \
    } while (0)

void func_01EB6580(int length, float *samples, const float *weights)
{
    int middle = length >> 3;
    int stride = 2 * middle;
    int twice = 2 * stride;
    int thrice = 3 * stride;
    float edge, firstBlend, thirdBlend;
    float firstReal = 1.0f, firstImag = 0.0f;
    float thirdReal = 1.0f, thirdImag = 0.0f;
    int i;

    {
        BUTTERFLY(0, r1, i1, r3, i3);
        samples[twice] = r1;
        samples[twice + 1] = i1;
        samples[thrice] = r3;
        samples[thrice + 1] = i3;
    }

    edge = weights[1];
    firstBlend = weights[2];
    thirdBlend = weights[3];
    weights += 4;
    for (i = 2; i < middle - 2; i += 4) {
        float oddFirstReal = firstBlend * (firstReal + weights[0]);
        float oddFirstImag = firstBlend * (firstImag + weights[1]);
        float oddThirdReal = thirdBlend * (thirdReal + weights[2]);
        float oddThirdImag = thirdBlend * (thirdImag - weights[3]);

        firstReal = weights[0];
        firstImag = weights[1];
        thirdReal = weights[2];
        thirdImag = -weights[3];
        weights += 4;
        ROTATE(i, oddFirstReal, oddFirstImag, oddThirdReal, oddThirdImag);
        ROTATE(i + 2, firstReal, firstImag, thirdReal, thirdImag);
        ROTATE(stride - i, oddFirstImag, oddFirstReal, oddThirdImag, oddThirdReal);
        ROTATE(stride - i - 2, firstImag, firstReal, thirdImag, thirdReal);
    }

    {
        float innerFirstReal = firstBlend * (firstReal + edge);
        float innerFirstImag = firstBlend * (firstImag + edge);
        float innerThirdReal = thirdBlend * (thirdReal - edge);
        float innerThirdImag = thirdBlend * (thirdImag - edge);

        ROTATE(middle - 2, innerFirstReal, innerFirstImag, innerThirdReal, innerThirdImag);
        {
            BUTTERFLY(middle, r1, i1, r3, i3);
            samples[k + twice] = edge * (r1 - i1);
            samples[k + twice + 1] = edge * (i1 + r1);
            samples[k + thrice] = -edge * (r3 + i3);
            samples[k + thrice + 1] = -edge * (i3 - r3);
        }
        ROTATE(middle + 2, innerFirstImag, innerFirstReal, innerThirdImag, innerThirdReal);
    }
}
