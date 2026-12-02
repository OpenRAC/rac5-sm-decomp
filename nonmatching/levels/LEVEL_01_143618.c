/* LEVEL_01.REL [0x143618, 0x1437A0), USA.
 * GNU EE divpad links 396/392 bytes, 70 differing words from +0x10.
 * The inlined vector updates preserve two reads of the active-object pointer.
 * Reopen with evidence for the object/state live ranges, the two vector
 * source addresses and the independently verified local bindings.
 */
typedef struct Moby Moby;

typedef struct {
    char reserved[0x7c];
    float previousY;
    float previousX;
    void (*update)(Moby *moby);
} CallbackState;

struct Moby {
    char reserved[0x10];
    float axisY[4];
    float axisX[4];
    float position[4];
    char reserved_40[0x18];
    CallbackState *data;
};

extern Moby *D_002071B4;
extern float func_07CA90(void *moby);
extern void func_07D008(Moby *moby, float *position, unsigned int joint);

static __inline__ void addScaled(float *position, const float *axis, float scale)
{
    position[0] += axis[0] * scale;
    position[1] += axis[1] * scale;
    position[2] += axis[2] * scale;
}

void func_143618(Moby *moby)
{
    if (D_002071B4 != 0) {
        CallbackState *data = D_002071B4->data;
        float phase = func_07CA90(moby);

        if (phase > 0.46666667f && phase < 1.23333335f) {
            float position[3];
            float changeY = 0.0f;
            float changeX = 0.0f;
            float previousY;

            func_07D008(moby, position, 56);
            previousY = data->previousY;
            if (previousY == 0.0f) {
                data->previousY = position[1];
            } else {
                data->previousY = position[1];
                changeY = position[1] - previousY;
                changeX = position[0] - data->previousX;
            }
            data->previousX = position[0];

            addScaled(D_002071B4->position, moby->axisY, changeY);
            addScaled(D_002071B4->position, moby->axisX, changeX);
        }
        data->update(moby);
    }
}
