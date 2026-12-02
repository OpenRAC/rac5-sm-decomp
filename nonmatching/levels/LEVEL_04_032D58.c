/* USA LEVEL_04.REL:0x032D58. Retained C candidate.
 * pinned/gnu-ee-trial -O2 -G0. 252/260 bytes, 65 differing words, first at
 * +0x0 at each of 2 isolated placements. Recover the addressable max-count
 * helper and the matrix object layout before revisiting the loop schedule.
 */
typedef struct {
    char pad00[8];
    float scale;
    char pad0C[0x14];
    float coefficient[3];
} Params;

typedef struct {
    float m00;
    int i04;
    float m08;
    int i0C;
    float m10;
    int i14;
    float m18;
    int i1C;
    float m20;
} Rotation;

extern float D_0020841C;
extern void func_12FF28(Rotation *rot, float angle);
extern void func_131BD0(float *out, float *left, float *right);

static __inline__ int *max_count(int *count, int *minimum)
{
    return (*count < *minimum) ? minimum : count;
}

void func_032D58(float *state, float *matrix, Params *params, float target)
{
    Rotation rotation;
    int count = (int)(D_0020841C * 59.998802185058594f);
    int minimum = 2;
    int n = *max_count(&count, &minimum);
    float k = params->coefficient[0];
    float damping = params->coefficient[1];
    float limit = params->coefficient[2];

    while (n > 0) {
        state[2] = (target - state[1]) * k - state[2] * damping;
        if (state[2] > limit)
            state[2] = limit;
        else if (state[2] < -limit)
            state[2] = -limit;
        state[1] += state[2];
        n--;
    }

    func_12FF28(&rotation, -(state[1] * params->scale));
    func_131BD0(matrix, matrix, (float *)&rotation);
}
