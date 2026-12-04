/* Dispatch the size-specific stages of the complex transform. */
extern void func_1EB6580(int, float *, const float *);
extern void func_1EB5EE8(int, int *, float *);
extern void func_1EB9E70(int, float *, int, const float *);
extern void func_1EB75A8(int, float *, int, const float *);
extern void func_1EB77B8(int, float *, int, const float *);
extern void func_1EB9F58(int, float *, int, const float *);
extern void func_1EB8640(float *, const float *);
extern void func_1EB91C0(float *, const float *);
extern void func_1EB9D60(float *);
extern void func_1EB9E28(float *);
extern void func_1EBA020(float *);
extern void func_1EBA0A8(float *);

void func_01EB9870(int size, float *samples, int *indices, int table_size,
                   const float *weights)
{
    if (size > 32) {
        int quarter = size >> 2;
        func_1EB6580(size, samples, weights + (table_size - quarter));
        if (size > 512) {
            func_1EB9E70(quarter, samples, table_size, weights);
            func_1EB75A8(quarter, samples + quarter, table_size, weights);
            func_1EB9E70(quarter, samples + 2 * quarter, table_size, weights);
            func_1EB9E70(quarter, samples + 3 * quarter, table_size, weights);
        } else if (quarter > 32) {
            func_1EB77B8(size, samples, table_size, weights);
        } else {
            func_1EB9F58(size, samples, table_size, weights);
        }
        func_1EB5EE8(size, indices, samples);
    } else if (size > 8) {
        if (size == 32) {
            func_1EB8640(samples, weights + (table_size - 8));
            func_1EB9D60(samples);
        } else {
            func_1EB91C0(samples, weights);
            func_1EB9E28(samples);
        }
    } else if (size == 8) {
        func_1EBA020(samples);
    } else if (size == 4) {
        func_1EBA0A8(samples);
    }
}
