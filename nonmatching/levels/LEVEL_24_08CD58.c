/* USA LEVEL_24.REL at 0x08CD58. Observed body 320 bytes.
 * Tests each pair in the record and queues records with a deviation.
 * The threshold is a single-precision constant widened to double.
 * The first component can skip the second test for its pair.
 * Pinned GNU EE -O2 -G0 changes entry and loop scheduling. Reopen by
 * recovering the original field anchor and loop-counter live range.
 * Isolated link 312/320 bytes, first difference at +0x4.
 */
struct Pair {
    float first;
    float second;
    char pad[0x34];
};

struct Record {
    char header[0x6c];
    unsigned int pair_count;
    char details[0x2c];
    struct Pair pairs[0];
};

extern double func_1BC018(float);
extern int func_1BBB48(double, double);
extern double func_1BB5B8(double, double);
extern unsigned int D_001C704C;
extern struct Record *D_00264000[64];

void func_08CD58(struct Record *record)
{
    unsigned int i;
    unsigned int count = record->pair_count;
    int enqueue = 0;
    struct Pair *pair = record->pairs;

    if (count != 0) {
        i = 0;
        do {
            double value = func_1BC018(pair->first);

            if (func_1BBB48(value, 0.0) < 0)
                value = func_1BB5B8(0.0, value);
            if (func_1BBB48(value, (double)0.00001f) > 0) {
                enqueue = 1;
            } else {
                value = func_1BC018(pair->second);
                if (func_1BBB48(value, 0.0) < 0)
                    value = func_1BB5B8(0.0, value);
                if (func_1BBB48(value, (double)0.00001f) > 0)
                    enqueue = 1;
            }
            pair++;
        } while (++i < count);
    }

    if (enqueue && D_001C704C < 64)
        D_00264000[D_001C704C++] = record;
}
