/* SCUS_976.15 boot, 0x01EB8B20..0x01EB91C0.
 * In-place 16-complex-sample terminal transform. The pair rotations use
 * weights [1] and [4..9]. Both branches read the input before it is overwritten.
 * Isolated pinned GNU compile and SN link at -O2 -G0 emit 2472 of 1696 bytes.
 * The first difference is +0x00 (560-byte frame instead of 256 bytes).
 * Scalar pair values reduce aggregate spills. Reopen when the two half
 * transforms can share shorter-lived partial sums with the same association.
 */
#define SUM_INPUT(name, index)                                                   \
    float name##Real = samples[2 * (index)] - samples[2 * (index) + 17];         \
    float name##Imag = samples[2 * (index) + 1] + samples[2 * (index) + 16]

#define DIFF_INPUT(name, index)                                                  \
    float name##Real = samples[2 * (index)] + samples[2 * (index) + 17];         \
    float name##Imag = samples[2 * (index) + 1] - samples[2 * (index) + 16]

#define ROTATE_PAIR(name, input, cosine, sine)                                   \
    float name##Real = (cosine) * input##Real - (sine) * input##Imag;             \
    float name##Imag = (cosine) * input##Imag + (sine) * input##Real

void func_01EB8B20(float *samples, const float *weights)
{
    float diagonal = weights[1];
    float c1 = weights[4], s1 = weights[5];
    float c3 = weights[6], s3 = weights[7];
    float c2 = weights[8], s2 = weights[9];
    SUM_INPUT(centerInput, 4);
    DIFF_INPUT(oppositeCenterInput, 4);
    SUM_INPUT(p0, 0);
    SUM_INPUT(sum1, 1);
    SUM_INPUT(sum2, 2);
    SUM_INPUT(sum3, 3);
    SUM_INPUT(sum5, 5);
    SUM_INPUT(sum6, 6);
    SUM_INPUT(sum7, 7);
    ROTATE_PAIR(p1, sum1, c1, s1);
    ROTATE_PAIR(p2, sum2, c2, s2);
    ROTATE_PAIR(p3, sum3, c3, s3);
    ROTATE_PAIR(p5, sum5, s3, c3);
    ROTATE_PAIR(p6, sum6, s2, c2);
    ROTATE_PAIR(p7, sum7, s1, c1);
    DIFF_INPUT(m0, 0);
    DIFF_INPUT(diff1, 1);
    DIFF_INPUT(diff2, 2);
    DIFF_INPUT(m3, 3);
    DIFF_INPUT(m5, 5);
    DIFF_INPUT(diff6, 6);
    DIFF_INPUT(m7, 7);
    ROTATE_PAIR(m1, diff1, c3, s3);
    ROTATE_PAIR(m2, diff2, s2, c2);
    ROTATE_PAIR(m6, diff6, c2, s2);


    {
        float centerReal = diagonal * (centerInputReal - centerInputImag);
        float centerImag = diagonal * (centerInputImag + centerInputReal);
        float real04 = p0Real + centerReal, imag04 = p0Imag + centerImag;
        float real26 = p2Real + p6Real, imag26 = p2Imag + p6Imag;
        float even0Real = real04 + real26, even0Imag = imag04 + imag26;
        float even2Real = real04 - real26, even2Imag = imag04 - imag26;
        float real15 = p1Real + p5Real, imag15 = p1Imag + p5Imag;
        float real37 = p3Real + p7Real, imag37 = p3Imag + p7Imag;
        float odd0Real = real15 + real37, odd0Imag = imag15 + imag37;
        float odd2Real = real15 - real37, odd2Imag = imag15 - imag37;

        samples[0] = even0Real + odd0Real;
        samples[1] = even0Imag + odd0Imag;
        samples[2] = even0Real - odd0Real;
        samples[3] = even0Imag - odd0Imag;
        samples[4] = even2Real - odd2Imag;
        samples[5] = even2Imag + odd2Real;
        samples[6] = even2Real + odd2Imag;
        samples[7] = even2Imag - odd2Real;
    }

    {
        float centerReal = diagonal * (centerInputReal - centerInputImag);
        float centerImag = diagonal * (centerInputImag + centerInputReal);
        float real04 = p0Real - centerReal, imag04 = p0Imag - centerImag;
        float real26 = p2Real - p6Real, imag26 = p2Imag - p6Imag;
        float even1Real = real04 - imag26, even1Imag = imag04 + real26;
        float even3Real = real04 + imag26, even3Imag = imag04 - real26;
        float real15 = p1Real - p5Real, imag15 = p1Imag - p5Imag;
        float real37 = p3Real - p7Real, imag37 = p3Imag - p7Imag;
        float odd1Real = real15 - imag37, odd1Imag = imag15 + real37;
        float odd3Real = real15 + imag37, odd3Imag = imag15 - real37;
        float rotated1Real = diagonal * (odd1Real - odd1Imag);
        float rotated1Imag = diagonal * (odd1Imag + odd1Real);
        float rotated3Real = diagonal * (odd3Real + odd3Imag);
        float rotated3Imag = diagonal * (odd3Real - odd3Imag);

        samples[8] = even1Real + rotated1Real;
        samples[9] = even1Imag + rotated1Imag;
        samples[10] = even1Real - rotated1Real;
        samples[11] = even1Imag - rotated1Imag;
        samples[12] = even3Real - rotated3Real;
        samples[13] = even3Imag + rotated3Imag;
        samples[14] = even3Real + rotated3Real;
        samples[15] = even3Imag - rotated3Imag;
    }

    {
        float centerReal = diagonal * (oppositeCenterInputReal + oppositeCenterInputImag);
        float centerImag = diagonal * (oppositeCenterInputReal - oppositeCenterInputImag);
        float evenReal = m0Real - centerReal, evenImag = m0Imag + centerImag;
        float edgeReal = m2Real - m6Real, edgeImag = m2Imag - m6Imag;
        float midReal = m2Real + m6Real, midImag = m2Imag + m6Imag;
        float thirdReal = s1 * m3Imag - c1 * m3Real;
        float thirdImag = s1 * m3Real + c1 * m3Imag;
        float fifthReal = c1 * m5Imag - s1 * m5Real;
        float fifthImag = c1 * m5Real + s1 * m5Imag;
        float seventhReal = s3 * m7Real - c3 * m7Imag;
        float seventhImag = c3 * m7Real + s3 * m7Imag;
        float real15 = m1Real - fifthImag, imag15 = m1Imag - fifthReal;
        float real37 = thirdReal + seventhImag, imag37 = thirdImag + seventhReal;
        float odd0Real = real15 - imag37, odd0Imag = imag15 - real37;
        float odd2Real = imag15 + real37, odd2Imag = real15 + imag37;
        float even0Real = evenReal + edgeReal, even0Imag = evenImag + edgeImag;
        float even2Real = evenReal - edgeReal, even2Imag = evenImag - edgeImag;
        float even1Real = m0Real + centerReal - midImag;
        float even1Imag = m0Imag - centerImag + midReal;
        float even3Real = m0Real + centerReal + midImag;
        float even3Imag = m0Imag - centerImag - midReal;
        float odd13Real = m1Real + fifthImag, odd13Imag = m1Imag + fifthReal;
        float odd57Real = thirdReal - seventhImag, odd57Imag = thirdImag - seventhReal;
        float odd1Real = odd13Real + odd57Real, odd1Imag = odd13Imag - odd57Imag;
        float odd3Real = odd13Real - odd57Real, odd3Imag = odd13Imag + odd57Imag;
        float rotated1Real = diagonal * (odd1Real - odd1Imag);
        float rotated1Imag = diagonal * (odd1Real + odd1Imag);
        float rotated3Real = diagonal * (odd3Imag + odd3Real);
        float rotated3Imag = diagonal * (odd3Real - odd3Imag);

        samples[16] = even0Real + odd0Real;
        samples[17] = even0Imag + odd0Imag;
        samples[18] = even0Real - odd0Real;
        samples[19] = even0Imag - odd0Imag;
        samples[20] = even2Real - odd2Real;
        samples[21] = even2Imag + odd2Imag;
        samples[22] = even2Real + odd2Real;
        samples[23] = even2Imag - odd2Imag;
        samples[24] = even1Real + rotated1Real;
        samples[25] = even1Imag + rotated1Imag;
        samples[26] = even1Real - rotated1Real;
        samples[27] = even1Imag - rotated1Imag;
        samples[28] = even3Real - rotated3Real;
        samples[29] = even3Imag + rotated3Imag;
        samples[30] = even3Real + rotated3Real;
        samples[31] = even3Imag - rotated3Imag;
    }
}
