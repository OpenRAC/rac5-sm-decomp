/* Quodrona matrix copy at 0x1A6C30. The caller passes a separate
 * stack destination. The branch copies the selected third row first.
 * The pinned compiler links 188 bytes with two differing words, first
 * at +0x5C. Recheck the ordering of the first common store and load. */

typedef struct {
    float x[16];
} Matrix;

typedef struct {
    char pad_00[4];
    Matrix first;
    Matrix second;
} Data;

typedef struct {
    char pad_00[0x58];
    Data *data;
} Obj;

void func_1A6C30(Obj *o, int first, float *dst)
{
    Data *data = o->data;
    Matrix *m;
    float x;

    if (first) {
        m = &data->first;
        dst[8] = m->x[8];
        dst[9] = m->x[9];
        dst[10] = m->x[10];
        dst[11] = m->x[11];
        x = data->first.x[0];
    } else {
        m = &data->second;
        dst[8] = m->x[8];
        dst[9] = m->x[9];
        dst[10] = m->x[10];
        dst[11] = m->x[11];
        x = data->second.x[0];
    }
    {
        float *__restrict__ out = dst;
        const float *__restrict__ in = m->x;
        out[0] = x;
        out[1] = in[1];
    }
    dst[2] = m->x[2];
    dst[3] = m->x[3];
    dst[4] = m->x[4];
    dst[5] = m->x[5];
    dst[6] = m->x[6];
    dst[7] = m->x[7];
    dst[12] = m->x[12];
    dst[13] = m->x[13];
    dst[14] = m->x[14];
    dst[15] = m->x[15];
}
