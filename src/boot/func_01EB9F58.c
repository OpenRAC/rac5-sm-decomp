extern void func_01EB8640(float *, const float *);
extern void func_01EB8B20(float *, const float *);
extern void func_01EB91C0(float *, const float *);
extern void func_01EB9378(float *, const float *);

void func_01EB9F58(int length, float *samples, int table_length, const float *table)
{
    if (length == 128) {
        const float *main_table = table + (table_length - 8);
        func_01EB8640(samples, main_table);
        func_01EB8B20(samples + 32, table + (table_length - 32));
        func_01EB8640(samples + 64, main_table);
        func_01EB8640(samples + 96, main_table);
    } else {
        const float *small_table = table + (table_length - 16);
        func_01EB91C0(samples, small_table);
        func_01EB9378(samples + 16, small_table);
        func_01EB91C0(samples + 32, small_table);
        func_01EB91C0(samples + 48, small_table);
    }
}

/*
 * USA boot func_01EB9F58, 0x01EB9F58..0x01EBA020.
 * Runs four transform calls using the retail 128-sample and alternate
 * paths. It preserves the distinct terminal calls and the table offsets in
 * both paths.
 * Isolated SN link with pinned -quiet -O2 -G0, pinned assembler reproduces
 * 200 body bytes. Complete boot integration and promotion remain pending.
 */
