/* LEVEL_10.REL:0x1BE750: count collected entries that differ from the selected value. */
extern float func_1BE200(float value);
extern unsigned int func_01BA68(void *out, int capacity, const void *position,
                               int include, int exclude, float range,
                               int filter, int shape);

int func_1BE750(char *object)
{
    int scratch[32];
    char *record = object + 0x30;
    char *state = *(char **)(object + 0x58);
    float scale = func_1BE200(*(float *)(state + 0x10));
    int count = func_01BA68(scratch, 0x20, record, 0x129, 0x101, scale, 0x22, 1);
    int result = count;
    if (count > 0) {
        int *cursor = scratch;
        int remaining = count;
        int target = *(int *)(*(char **)state + 0x59C);
        do {
            if (*cursor == target)
                result--;
            cursor++;
            remaining--;
        } while (remaining != 0);
    }
    return result;
}
