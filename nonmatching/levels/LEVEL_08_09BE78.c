/* LEVEL_08.REL:0x09BE78.
 * Queues a record if any tested horizontal component exceeds the threshold in magnitude.
 * pinned / gnu-ee-trial links 312 of 320 bytes.
 * 58 differing words, first at +0x4.
 * Reopen by reviewing the following condition.
 * Recover the paired-component loop lifetimes and branch-likely layout around the software double comparisons.
 */
struct Record;

extern double func_233EC8(float);
extern int dpcmp(double, double) __asm__("func_2339F8");
extern double dpsub(double, double) __asm__("func_233468");
extern unsigned int D_0023F28C;
extern struct Record *D_002E73C0[64];

void func_09BE78(struct Record *record)
{
    char *raw = (char *)record;
    unsigned int count = *(unsigned int *)(raw + 0x6C);
    unsigned int i;
    unsigned int hit = 0;
    char *pair = raw + 0x9C;
    double limit = (double)0.00001f;

    for (i = 0; i < count; ++i, pair += 0x3C) {
        double x = func_233EC8(*(float *)pair);

        if (dpcmp(x, 0.0) < 0)
            x = dpsub(0.0, x);
        if (dpcmp(x, limit) > 0) {
            hit = 1;
        } else {
            double y = func_233EC8(*(float *)(pair + 4));

            if (dpcmp(y, 0.0) < 0)
                y = dpsub(0.0, y);
            if (dpcmp(y, limit) > 0)
                hit = 1;
        }
    }
    if (hit && D_0023F28C < 64)
        D_002E73C0[D_0023F28C++] = record;
}
