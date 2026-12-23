/* RAC5 role
 * Symbol: func_01EB9870
 * Name: ComplexTransformForward
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Runs the forward complex Fourier transform in place for a power
 *   of two. Above 32 values it runs the first pass, finishes the quarters by
 *   the size and puts the result into order; 32, 16, 8 and 4 values have
 *   routines of their own.
 * Evidence: rdft and ddct call it. func_01EB6580 is the first pass,
 *   func_01EB5EE8 the reordering and func_01EBA020 the routine for eight
 *   values. The structure is that of the same routine in the public Ooura FFT
 *   package.
 * Scope: SCUS_976.15, BOOT 0x01EB9870, one placement
 */

/* USA boot 0x01EB9870, 424 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
extern void func_01EB6580(int, float *, const float *);
extern void func_01EB5EE8(int, int *, float *);
extern void func_01EB9E70(int, float *, int, const float *);
extern void func_01EB75A8(int, float *, int, const float *);
extern void func_01EB77B8(int, float *, int, const float *);
extern void func_01EB9F58(int, float *, int, const float *);
extern void func_01EB8640(float *, const float *);
extern void func_01EB91C0(float *, const float *);
extern void func_01EB9D60(float *);
extern void func_01EB9E28(float *);
extern void func_01EBA020(float *);
extern void func_01EBA0A8(float *);

void func_01EB9870(int size, float *samples, int *indices, int table_size,
                   const float *weights)
{
    if (size > 32) {
        int quarter = size >> 2;
        func_01EB6580(size, samples, weights + (table_size - quarter));
        if (size > 512) {
            func_01EB9E70(quarter, samples, table_size, weights);
            func_01EB75A8(quarter, samples + quarter, table_size, weights);
            func_01EB9E70(quarter, samples + 2 * quarter, table_size, weights);
            func_01EB9E70(quarter, samples + 3 * quarter, table_size, weights);
        } else if (quarter > 32) {
            func_01EB77B8(size, samples, table_size, weights);
        } else {
            func_01EB9F58(size, samples, table_size, weights);
        }
        func_01EB5EE8(size, indices, samples);
    } else if (size > 8) {
        if (size == 32) {
            func_01EB8640(samples, weights + (table_size - 8));
            func_01EB9D60(samples);
        } else {
            func_01EB91C0(samples, weights);
            func_01EB9E28(samples);
        }
    } else if (size == 8) {
        func_01EBA020(samples);
    } else if (size == 4) {
        func_01EBA0A8(samples);
    }
}
