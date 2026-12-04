extern int rand(void);
extern void *func_097658(int *out, int handle, int count);

typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Tail {
    float v[3];
    void *obj;
    V3 a;
    V3 b;
} Tail;

void func_1E5F50(int handle, char *obj, float *vec, V3 *va, V3 *vb, int count, float f12, float f13)
{
    int n;
    char *r;
    char *end;
    char *p;
    Tail *t;
    float x, y, z;
    float f;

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
        end = r + n * 0x2C;
        for (p = r; p != end; p += 0x2C) {
            t = (Tail *)(r + 4);
            t->v[0] = x;
            t->v[1] = y;
            t->v[2] = z;
            *(float *)r = 1.0f - (1.0f - f) * *(float *)(obj + 0xC);
            t->obj = obj;
            t->a = *va;
            t->b = *vb;
            f += f13;
            r += 0x2C;
        }
        count -= n;
    }
}
