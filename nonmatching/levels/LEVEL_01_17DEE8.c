/*
 * USA LEVEL_01.REL:0x17DEE8, pinned -O2 -G0.
 * 408/396 linked bytes, 98 differing words,
 * first difference at +0x4.
 * Reopen when evidence can confirm the three emitter contracts and recover
 * the cursor of the nested loops.
 */

typedef struct {
    int count;
    float scale;
} GeometryConfig;

typedef struct {
    void *vertices;
    int count;
    int state;
} Geometry;

extern const GeometryConfig D_00222A10[2];
extern Geometry D_00396AC4[2][2];

extern void func_09D198(void *vertices, int rows, int columns,
                        int mode, float first_angle, float last_angle, float scale);
extern void func_09DA48(void *vertices, int rows, int columns,
                        int mode, float first_angle, float last_angle, float scale);
extern void func_09CC10(void *vertices, int rows, int columns,
                        int mode, float first_angle, float last_angle, float scale);

void func_17DEE8(void)
{
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            Geometry *geometry = &D_00396AC4[i][j];
            float scale = D_00222A10[j].scale;
            int columns = D_00222A10[j].count * (2 * i + 1);
            int n = columns + 1;

            if (1.0f <= scale) {
                geometry->count = 4 * n + 1;
                func_09D198(geometry->vertices, geometry->count, columns,
                            0, 0.0f, 6.2831854820251465f, scale);
            } else if (0.0f < scale) {
                geometry->count = 6 * n + 2;
                func_09DA48(geometry->vertices, geometry->count, columns,
                            0, 0.0f, 6.2831854820251465f, scale);
            } else {
                geometry->count = 2 * n;
                func_09CC10(geometry->vertices, geometry->count, columns,
                            0, 0.0f, 6.2831854820251465f, scale);
            }
        }
    }
}
