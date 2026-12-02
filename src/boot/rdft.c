/* Independent reconstruction of the measured single-precision program.
 * See Takuya Ooura's FFT package for the split-radix reference.
 * https://www.kurims.kyoto-u.ac.jp/~ooura/fft.html
 */
/*
 * USA SCUS_976.15, 0x01EB95A8..0x01EB975C.
 * In-place real transform using two cached coefficient regions. work[0]
 * and work[1] are the region lengths. work + 2 is the transform scratch.
 * The pinned GNU chain and isolated SN link reproduce all 436 body bytes.
 */
extern void func_01EB5CC8(int length, int *work, float *weights);
extern void func_01EB9760(int length, int *work, float *coefficients);
extern void func_01EB9870(int n, float *a, int *scratch, int nw, const float *weights);
extern void func_01EB9A18(int n, float *a, int *scratch, int nw, const float *weights);
extern void func_01EB9BC0(int n, float *a, int nc, const float *coefficients);
extern void func_01EB9C90(int n, float *a, int nc, const float *coefficients);

void rdft(int n, int direction, float *a, int *work, float *weights)
{
    int nw = work[0];
    int nc;

    if (n > (int)((unsigned int)nw << 2)) {
        nw = n >> 2;
        func_01EB5CC8(nw, work, weights);
    }
    nc = work[1];
    if (n > (int)((unsigned int)nc << 2)) {
        nc = n >> 2;
        func_01EB9760(nc, work, weights + nw);
    }

    if (direction >= 0) {
        float difference;

        if (n > 4) {
            func_01EB9870(n, a, work + 2, nw, weights);
            func_01EB9BC0(n, a, nc, weights + nw);
        } else if (n == 4) {
            func_01EB9870(n, a, work + 2, nw, weights);
        }
        difference = a[0] - a[1];
        a[0] = a[0] + a[1];
        a[1] = difference;
    } else {
        a[1] = (a[0] - a[1]) * 0.5f;
        a[0] -= a[1];
        if (n > 4) {
            func_01EB9C90(n, a, nc, weights + nw);
            func_01EB9A18(n, a, work + 2, nw, weights);
        } else if (n == 4) {
            func_01EB9A18(n, a, work + 2, nw, weights);
        }
    }
}
