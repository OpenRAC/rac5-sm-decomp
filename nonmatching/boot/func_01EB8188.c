/* USA boot 0x01EB8188. In-place butterfly over four interleaved complex groups.
 * The gnu-ee-trial isolated SN link emits 1308 bytes against 1204.
 * The first difference is at entry. Reopen with row pointers whose lifetimes
 * avoid the extra integer saves and preserve the forward and mirror phases.
 */
static inline void split_pairs(float *data, int step, float *real, float *cross)
{
    float a0 = data[0];
    float a1 = data[1];
    float b0 = data[step];
    float b1 = data[step + 1];
    float c0 = data[2 * step];
    float c1 = data[2 * step + 1];
    float d0 = data[3 * step];
    float d1 = data[3 * step + 1];

    real[0] = a0 - c1;
    real[1] = a1 + c0;
    real[2] = a0 + c1;
    real[3] = a1 - c0;
    cross[0] = b0 - d1;
    cross[1] = b1 + d0;
    cross[2] = b0 + d1;
    cross[3] = b1 - d0;
}

static inline void rotate_pairs(float *data, int step, const float *w, const float *v)
{
    float real[4], cross[4];
    float r, i, u, t;
    float w3 = -w[3];
    float v3 = -v[3];

    split_pairs(data, step, real, cross);
    r = w[0] * real[0] - w[1] * real[1];
    i = w[0] * real[1] + w[1] * real[0];
    u = v[1] * cross[0] - v[0] * cross[1];
    t = v[1] * cross[1] + v[0] * cross[0];
    data[0] = r + u;
    data[1] = i + t;
    data[step] = r - u;
    data[step + 1] = i - t;

    r = w[2] * real[2] + w3 * real[3];
    i = w[2] * real[3] - w3 * real[2];
    u = v3 * cross[2] + v[2] * cross[3];
    t = v3 * cross[3] - v[2] * cross[2];
    data[2 * step] = r + u;
    data[2 * step + 1] = i + t;
    data[3 * step] = r - u;
    data[3 * step + 1] = i - t;
}

void func_01EB8188(int count, float *data, const float *weights)
{
    int half = count >> 3;
    int step = 2 * half;
    int j;
    float real[4], cross[4];
    float r, i, u, t;
    const float *middle = weights + step;
    float first_weight = weights[1];

    split_pairs(data, step, real, cross);
    t = first_weight * (cross[1] + cross[0]);
    u = first_weight * (cross[0] - cross[1]);
    data[0] = real[0] + u;
    data[1] = real[1] + t;
    data[step] = real[0] - u;
    data[step + 1] = real[1] - t;
    u = first_weight * (cross[3] + cross[2]);
    t = first_weight * (cross[2] - cross[3]);
    data[2 * step] = real[2] - u;
    data[2 * step + 1] = real[3] + t;
    data[3 * step] = real[2] + u;
    data[3 * step + 1] = real[3] - t;

    for (j = 2; j < half; j += 2) {
        const float *forward = weights + 2 * j;
        const float *reverse = weights + 2 * (step - j);
        rotate_pairs(data + j, step, forward, reverse);
        rotate_pairs(data + step - j, step, reverse, forward);
    }

    data += half;
    split_pairs(data, step, real, cross);
    r = middle[0] * real[0] - middle[1] * real[1];
    i = middle[0] * real[1] + middle[1] * real[0];
    u = middle[1] * cross[0] - middle[0] * cross[1];
    t = middle[1] * cross[1] + middle[0] * cross[0];
    data[0] = r + u;
    data[1] = i + t;
    data[step] = r - u;
    data[step + 1] = i - t;

    r = middle[1] * real[2] - middle[0] * real[3];
    i = middle[1] * real[3] + middle[0] * real[2];
    u = middle[0] * cross[2] - middle[1] * cross[3];
    t = middle[0] * cross[3] + middle[1] * cross[2];
    data[2 * step] = r - u;
    data[2 * step + 1] = i - t;
    data[3 * step] = r + u;
    data[3 * step + 1] = i + t;
}
