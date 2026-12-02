/* LEVEL_05:0x1BFAC8 -- placement copy of LEVEL_01_1D0E38.c: spawns six randomly tinted effects at table positions for each active slot, unless a state check says to skip. */

extern char D_00220E40[];
extern int D_001F7F94;
extern unsigned int D_001E57F4;
extern float D_00216458[][3];

extern int rand(void);
extern int func_0687E8(void *g);
extern void func_121920(float *out, void *a0, float *in);
typedef struct RenderContext RenderContext;

extern RenderContext *func_096988(unsigned int slot, int alternate);
extern void func_097E20(RenderContext *context, const float *position,
                        unsigned int effect_flags, float width, float height,
                        unsigned int color, int depth_offset);

static __inline__ void emit_1D0E38(float *pos, unsigned int g, unsigned int col)
{
    unsigned int j;
    unsigned int mask;

    for (j = 0; j < 1; j++) {
        mask = 1 << j;
        if (D_001E57F4 & mask) {
            func_097E20(func_096988(j, 0), pos, g, 0.3f, 0.3f, col, 0);
        }
    }
}

void func_1BFAC8(void *a0)
{
    float v[3];
    unsigned int i;
    unsigned int col;

    if (func_0687E8(D_00220E40) != 0) {
        if ((*(unsigned long long *)(D_00220E40 + 0x960) & 0x80000000000ULL) == 0) {
            return;
        }
    }
    for (i = 0; i < 6; i++) {
        col = rand() % 0x333333 + 0xFF000000;
        func_121920(v, a0, D_00216458[i]);
        emit_1D0E38(v, D_001F7F94, col);
    }
}
