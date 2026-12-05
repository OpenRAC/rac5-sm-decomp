typedef struct Entry {
    float x;
    int y;
    float z;
} Entry;

typedef struct Target {
    char pad_00[8];
    float x;
} Target;

typedef struct Inner {
    char pad_00[0x48];
    Target *target;
} Inner;

typedef struct State {
    Inner *inner;
    char pad_04[0x138];
    int index;
    int y;
    float z;
} State;

extern State D_002F4F88;
extern Entry D_00171AF0[];
extern void func_0619E8(Inner *inner, int index, int blend, int transfer, float begin, float end);

void func_134680(int idx, float time, float rate_in)
{
    Target *dst;
    float pose;
    int value;
    float rate;

    Inner *inner = D_002F4F88.inner;
    func_0619E8(inner, idx, 0, 1, rate_in, time);
    D_002F4F88.index = idx;
    dst = D_002F4F88.inner->target;
    pose = D_00171AF0[idx].x;
    value = D_00171AF0[idx].y;
    rate = D_00171AF0[idx].z;
    dst->x = pose;
    D_002F4F88.y = value;
    D_002F4F88.z = rate;
}
