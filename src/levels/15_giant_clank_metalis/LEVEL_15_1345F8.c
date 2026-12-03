/* Select an entry, blend its pose and store the entry in the shared state. */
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
extern void func_061910(Inner *inner, float t, unsigned int idx);

void func_1345F8(int idx, float time)
{
    Target *dst;
    float pose;
    int value;
    float rate;

    func_061910(D_002F4F88.inner, time, idx);
    D_002F4F88.index = idx;
    dst = D_002F4F88.inner->target;
    pose = D_00171AF0[idx].x;
    value = D_00171AF0[idx].y;
    rate = D_00171AF0[idx].z;
    dst->x = pose;
    D_002F4F88.y = value;
    D_002F4F88.z = rate;
}
