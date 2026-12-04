/* Build the paired cosine/sine table used by the real transform. */
extern float radcos(float angle);
extern float radsin(float angle);

void func_01EB9760(int count, int *table_state, float *table)
{
    table_state[1] = count;
    if (count > 1) {
        int half = count >> 1;
        float step = 0.7853981633974483f / (float)half;
        float midpoint = radcos(step * (float)half);
        int i;

        table[0] = midpoint;
        table[half] = midpoint * 0.5f;
        for (i = 1; i < half; i++) {
            float angle = step * (float)i;
            table[i] = radcos(angle) * 0.5f;
            table[count - i] = radsin(angle) * 0.5f;
        }
    }
}
