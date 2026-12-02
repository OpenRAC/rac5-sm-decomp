extern void func_01EB8640(float *, const float *);
extern void func_01EB8B20(float *, const float *);
extern void func_01EB91C0(float *, const float *);
extern void func_01EB9378(float *, const float *);

void func_01EBA318(int length, float *samples, int table_length, const float *table)
{
    if (length == 128) {
        const float *main_table = table + (table_length - 8);
        const float *alternate_table;
        func_01EB8640(samples, main_table);
        alternate_table = table + (table_length - 32);
        func_01EB8B20(samples + 32, alternate_table);
        func_01EB8640(samples + 64, main_table);
        func_01EB8B20(samples + 96, alternate_table);
    } else {
        const float *small_table = table + (table_length - 16);
        func_01EB91C0(samples, small_table);
        func_01EB9378(samples + 16, small_table);
        func_01EB91C0(samples + 32, small_table);
        func_01EB9378(samples + 48, small_table);
    }
}
