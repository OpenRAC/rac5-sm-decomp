/* LEVEL_10:0x18EC70 -- queries nearby actors, calls each one's hook, then probes once more unless the state byte is 5. */
struct Vec3 { float x, y, z; };
typedef union {
    float values[4];
    struct Vec3 position;
} QueryBuffer;

typedef void (*Hook)(float f, char *self, int a, int b, float *buf, char *g, char *obj);

extern char D_0022C6D8[];
extern char D_00220E18[];
extern void func_123D68(float *buf, char *obj, char *g);
extern unsigned int func_01BA68(void *out, int capacity, const void *position,
                               int include, int exclude, float range,
                               int filter, int shape);
extern int func_01EFD0(struct Vec3 *projected, struct Vec3 *adjusted,
                       struct Vec3 *position, int a, int b, float radius);

int func_18EC70(char *obj)
{
    QueryBuffer buf;
    char *ents[4];
    struct Vec3 va;
    struct Vec3 vb;
    unsigned int count;
    unsigned int i;
    int found;
    Hook fn;

    found = 0;
    func_123D68(buf.values, obj, D_0022C6D8);
    buf.values[3] = 1.0f;
    count = func_01BA68(ents, 4, buf.values, 0x129, 0x101, 3.0f, 0xAE3E, 1);
    for (i = 0; i < count; i++) {
        fn = *(Hook *)(*(char **)(ents[i] + 0x40) + 0x20);
        if (fn != 0) {
            fn(50.0f, ents[i], 0, 3, buf.values, D_00220E18, obj);
        }
        found = 1;
    }
    if (*(unsigned char *)(obj + 0x45) != 5) {
        return func_01EFD0(&va, &vb, &buf.position, 0x129, 0x101, 1.5f) ? 1 : found;
    }
    return found;
}
