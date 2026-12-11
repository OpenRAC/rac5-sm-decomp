/* USA LEVEL_08.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1E2990.c
   (LEVEL_01.REL 0x1E2990), placed at 0x226138..+260. Calls and data
   use this module's local addresses; the comments below describe the original. */
extern int rand(void);
extern void *func_09F6B0(int *out, int handle, int count);

typedef struct Tail {
    float v[3];
    void *obj;
} Tail;

void func_1E2990(int handle, char *obj, float *vec, int count, float f12, float f13)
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
        r = func_09F6B0(&n, handle, count);
        if (n == 0) {
            break;
        }
        end = r + n * 0x14;
        for (p = r; p != end; p += 0x14) {
            t = (Tail *)(r + 4);
            t->v[0] = x;
            t->v[1] = y;
            t->v[2] = z;
            *(float *)r = 1.0f - (1.0f - f) * *(float *)(obj + 0xC);
            t->obj = obj;
            f += f13;
            r += 0x14;
        }
        count -= n;
    }
}
