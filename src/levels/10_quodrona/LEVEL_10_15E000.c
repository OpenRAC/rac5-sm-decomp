extern unsigned int func_01BA68(void *out, int capacity, const void *position,
                               int include, int exclude, float range,
                               int filter, int shape);

void func_15E000(char *record, float range)
{
    char scratch[128];
    func_01BA68(scratch, 0x20, record + 0x30, 0x129, 0x101, range, 2, 1);
}
