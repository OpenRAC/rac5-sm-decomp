/* LEVEL_15:0x132450 -- stores a helper result into the collision work area using a count-scaled size argument. */

struct State {
    unsigned char pad0[0xF4];
    float *scratch_vertices;
    int count;
};

extern struct State D_002F3D20;
extern char D_00171590[];

void *func_0D4F30(int align, int size, int type, char *file, int line);

void func_132450(void)
{
    struct State *s;

    s = &D_002F3D20;
    s->scratch_vertices = func_0D4F30(16, s->count * 12, 0, D_00171590, 0x2B0);
}
