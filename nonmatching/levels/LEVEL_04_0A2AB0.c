/* USA LEVEL_04.REL:0x0A2AB0. Retained C candidate.
 * gnu-ee-trial-divpad/gnu-ee-trial -O2 -G0. 404/400 bytes, 86 differing
 * words, first at +0x4. Confirm ownership of the 24 bytes after the return
 * and recover the nested-strip loop scheduling.
 */
typedef struct {
    float position[2];
    float upper_edge;
    char pad0C[4];
    float weights[4];
    float edges[2];
    unsigned int reserved;
    float reference_y;
} GridVertex;

void func_0A2AB0(char *table, int stride, int columns, int rows)
{
    GridVertex *output = (GridVertex *)table;
    const float coordinate_scale = 1.0f / 32768.0f;
    float x_step = 2.0f / columns;
    float y_step = 2.0f / rows;
    int v_step = 32768 / rows;
    int u_step = 32768 / columns;
    unsigned int u = 0;
    unsigned int v = 0;
    float x = -1.0f;
    float y = 1.0f;
    unsigned int row;

    for (row = 0; row < (unsigned int)rows; row++) {
        unsigned int column;
        float v0 = (float)(int)v * coordinate_scale;
        float y1 = y - y_step;
        int next_u_step = -u_step;
        float next_x_step = -x_step;

        v += v_step;
        for (column = 0; column <= (unsigned int)columns; column++) {
            float u0 = (float)(int)u * coordinate_scale;

            output[0].position[0] = u0;
            output[0].position[1] = v0;
            output[0].upper_edge = y;
            output[0].weights[0] = 128.0f;
            output[0].weights[1] = 128.0f;
            output[0].weights[2] = 128.0f;
            output[0].weights[3] = 128.0f;
            output[0].edges[0] = x;
            output[0].edges[1] = y;
            output[0].reserved = 0;
            output[0].reference_y = y;
            output[1].position[0] = u0;
            output[1].upper_edge = y;
            output[1].weights[0] = 128.0f;
            output[1].weights[1] = 128.0f;
            output[1].position[1] = (float)v * coordinate_scale;
            output[1].weights[2] = 128.0f;
            output[1].weights[3] = 128.0f;
            output[1].edges[0] = x;
            output[1].edges[1] = y1;
            output[1].reserved = 0;
            output[1].reference_y = y;

            x += x_step;
            u += u_step;
            output += 2;
        }
        x_step = next_x_step;
        u_step = next_u_step;
        y = y1;
        x += x_step;
        u += u_step;
    }
}
