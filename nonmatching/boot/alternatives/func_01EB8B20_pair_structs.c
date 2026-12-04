/* SCUS_976.15 boot, 0x01EB8B20..0x01EB91C0.
 * Pair-struct alternative for the 16-complex-sample transform.
 * Isolated pinned GNU compile and SN link at -O2 -G0 emit 4608 of 1696 bytes.
 * The first difference is +0x00. Use this as a reference for the pair
 * arithmetic if an aggregate-scalarization route becomes available.
 */
typedef struct {
    float real;
    float imag;
} FftPair;

static __inline__ FftPair rotate(float real, float imag, float cosine, float sine)
{
    FftPair result;
    result.real = cosine * real - sine * imag;
    result.imag = cosine * imag + sine * real;
    return result;
}

static __inline__ FftPair combine(const float *samples, int k)
{
    FftPair result;
    result.real = samples[2 * k] - samples[2 * k + 17];
    result.imag = samples[2 * k + 1] + samples[2 * k + 16];
    return result;
}

static __inline__ FftPair combineOpposite(const float *samples, int k)
{
    FftPair result;
    result.real = samples[2 * k] + samples[2 * k + 17];
    result.imag = samples[2 * k + 1] - samples[2 * k + 16];
    return result;
}

static __inline__ FftPair rotatePair(FftPair pair, float cosine, float sine)
{
    return rotate(pair.real, pair.imag, cosine, sine);
}

void func_01EB8B20(float *samples, const float *weights)
{
    float diagonal = weights[1];
    float c1 = weights[4], s1 = weights[5];
    float c3 = weights[6], s3 = weights[7];
    float c2 = weights[8], s2 = weights[9];
    FftPair center = combine(samples, 4);
    FftPair oppositeCenter = combineOpposite(samples, 4);
    FftPair p0 = combine(samples, 0);
    FftPair p1 = rotatePair(combine(samples, 1), c1, s1);
    FftPair p2 = rotatePair(combine(samples, 2), c2, s2);
    FftPair p3 = rotatePair(combine(samples, 3), c3, s3);
    FftPair p5 = rotatePair(combine(samples, 5), s3, c3);
    FftPair p6 = rotatePair(combine(samples, 6), s2, c2);
    FftPair p7 = rotatePair(combine(samples, 7), s1, c1);
    FftPair m0 = combineOpposite(samples, 0);
    FftPair m1 = rotatePair(combineOpposite(samples, 1), c3, s3);
    FftPair m2 = rotatePair(combineOpposite(samples, 2), s2, c2);
    FftPair m3 = combineOpposite(samples, 3);
    FftPair m5 = combineOpposite(samples, 5);
    FftPair m6 = rotatePair(combineOpposite(samples, 6), c2, s2);
    FftPair m7 = combineOpposite(samples, 7);

    {
        float centerReal = diagonal * (center.real - center.imag);
        float centerImag = diagonal * (center.imag + center.real);
        float real04 = p0.real + centerReal, imag04 = p0.imag + centerImag;
        float real26 = p2.real + p6.real, imag26 = p2.imag + p6.imag;
        float even0Real = real04 + real26, even0Imag = imag04 + imag26;
        float even2Real = real04 - real26, even2Imag = imag04 - imag26;
        float real15 = p1.real + p5.real, imag15 = p1.imag + p5.imag;
        float real37 = p3.real + p7.real, imag37 = p3.imag + p7.imag;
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
        float centerReal = diagonal * (center.real - center.imag);
        float centerImag = diagonal * (center.imag + center.real);
        float real04 = p0.real - centerReal, imag04 = p0.imag - centerImag;
        float real26 = p2.real - p6.real, imag26 = p2.imag - p6.imag;
        float even1Real = real04 - imag26, even1Imag = imag04 + real26;
        float even3Real = real04 + imag26, even3Imag = imag04 - real26;
        float real15 = p1.real - p5.real, imag15 = p1.imag - p5.imag;
        float real37 = p3.real - p7.real, imag37 = p3.imag - p7.imag;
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
        float centerReal = diagonal * (oppositeCenter.real + oppositeCenter.imag);
        float centerImag = diagonal * (oppositeCenter.real - oppositeCenter.imag);
        float evenReal = m0.real - centerReal, evenImag = m0.imag + centerImag;
        float edgeReal = m2.real - m6.real, edgeImag = m2.imag - m6.imag;
        float midReal = m2.real + m6.real, midImag = m2.imag + m6.imag;
        float thirdReal = s1 * m3.imag - c1 * m3.real;
        float thirdImag = s1 * m3.real + c1 * m3.imag;
        float fifthReal = c1 * m5.imag - s1 * m5.real;
        float fifthImag = c1 * m5.real + s1 * m5.imag;
        float seventhReal = s3 * m7.real - c3 * m7.imag;
        float seventhImag = c3 * m7.real + s3 * m7.imag;
        float real15 = m1.real - fifthImag, imag15 = m1.imag - fifthReal;
        float real37 = thirdReal + seventhImag, imag37 = thirdImag + seventhReal;
        float odd0Real = real15 - imag37, odd0Imag = imag15 - real37;
        float odd2Real = imag15 + real37, odd2Imag = real15 + imag37;
        float even0Real = evenReal + edgeReal, even0Imag = evenImag + edgeImag;
        float even2Real = evenReal - edgeReal, even2Imag = evenImag - edgeImag;
        float even1Real = m0.real + centerReal - midImag;
        float even1Imag = m0.imag - centerImag + midReal;
        float even3Real = m0.real + centerReal + midImag;
        float even3Imag = m0.imag - centerImag - midReal;
        float odd13Real = m1.real + fifthImag, odd13Imag = m1.imag + fifthReal;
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
