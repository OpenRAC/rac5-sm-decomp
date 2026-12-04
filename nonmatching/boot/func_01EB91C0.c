/* Complex transform of eight interleaved sample pairs. */
void func_01EB91C0(float *samples, const float *weights)
{
    float sum0r = samples[0] + samples[8];
    float diff0r = samples[0] - samples[8];
    float sum0i = samples[1] + samples[9];
    float diff0i = samples[1] - samples[9];
    float sum2r = samples[4] + samples[12];
    float diff2r = samples[4] - samples[12];
    float sum2i = samples[5] + samples[13];
    float diff2i = samples[5] - samples[13];
    float even_dr = sum0r - sum2r;
    float even_di = sum0i - sum2i;
    float even_sr = sum0r + sum2r;
    float even_si = sum0i + sum2i;
    float sum1r = samples[2] + samples[10];
    float sum1i = samples[3] + samples[11];
    float weight = weights[1];
    float sum3r = samples[6] + samples[14];
    float sum3i = samples[7] + samples[15];
    float even_pr = diff0r + diff2i;
    float even_pi = diff0i - diff2r;
    float even_qr = diff0r - diff2i;
    float even_qi = diff0i + diff2r;
    float diff1r = samples[2] - samples[10];
    float diff1i = samples[3] - samples[11];
    float diff3r = samples[6] - samples[14];
    float diff3i = samples[7] - samples[15];
    float odd_dr = sum1r - sum3r;
    float odd_di = sum1i - sum3i;
    float odd_sr = sum1r + sum3r;
    float odd_si = sum1i + sum3i;
    float odd_qr = diff1r - diff3i;
    float odd_qi = diff1i + diff3r;
    float odd_pr = diff1r + diff3i;
    float odd_pi = diff1i - diff3r;
    float rot_qi = weight * (odd_qr + odd_qi);
    float rot_qr = weight * (odd_qr - odd_qi);
    float rot_pr = weight * (odd_pr + odd_pi);
    float rot_pi = weight * (odd_pr - odd_pi);

    samples[11] = even_qi - rot_qi;
    samples[10] = even_qr - rot_qr;
    samples[14] = even_pr + rot_pr;
    samples[15] = even_pi - rot_pi;
    samples[2] = even_sr - odd_sr;
    samples[3] = even_si - odd_si;
    samples[6] = even_dr + odd_di;
    samples[7] = even_di - odd_dr;
    samples[8] = even_qr + rot_qr;
    samples[9] = even_qi + rot_qi;
    samples[12] = even_pr - rot_pr;
    samples[13] = even_pi + rot_pi;
    samples[0] = even_sr + odd_sr;
    samples[1] = even_si + odd_si;
    samples[4] = even_dr - odd_di;
    samples[5] = even_di + odd_dr;
}
