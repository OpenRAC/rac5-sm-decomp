/* USA LEVEL_01.REL:0x1E3388, retained 324-byte C attempt (3 December 2026); no matching credit.
 * gnu-ee-trial-divpad: 324 bytes, 71/81 equal words, same family as
 * LEVEL_01_1E2990.c and LEVEL_01_1E5F50.c. Only the order of the floating-
 * point multiplications and additions in the loop body and their register
 * numbers differ.
 * Reopen with the original statement order of the record initialisation.
 */
extern int rand(void);
extern void *func_097658(int *out, int handle, int count);

typedef struct Tail {
    float v[3];
    void *obj;
    float w[3];
} Tail;

void func_1E3388(int handle, char *obj, float *vec, float *dir, float f12, float f13, int count)
{
    int n;
    char *r;
    char *end;
    char *p;
    float *q;
    float x, y, z;
    float f;
    float a, b, c, k;

    x = vec[0];
    y = vec[1];
    z = vec[2];
    rand();
    f = f12;
    while (count > 0) {
        r = func_097658(&n, handle, count);
        if (n == 0) {
            break;
        }
        end = r + n * 0x20;
        for (p = r; p != end; p += 0x20) {
            q = (float *)(r + 0x14);
            b = dir[1];
            c = dir[2];
            a = dir[0];
            k = 1.0f - f;
            f += f13;
            q[1] = b + *(float *)(obj + 0x14) * k;
            q[-3] = y + b * k;
            q[0] = a;
            q[-2] = z + c * k;
            q[2] = c;
            q[-4] = x + a * k;
            q[-5] = 1.0f - k * *(float *)(obj + 0x18);
            ((char **)q)[-1] = obj;
            r += 0x20;
        }
        count -= n;
    }
}
