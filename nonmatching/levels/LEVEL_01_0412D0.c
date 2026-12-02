/* USA LEVEL_01.REL:0x0412D0, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 268/276 bytes, 55 differing words, first difference +0x14.
 * Isolated links reproduced the complete body at 0/20 placements.
 * Reopen: Recover the mixed divide padding and register lifetimes of the frame-window booleans, then verify the final callee and its data bindings.
 * No matching credit.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x48];
    float *descriptor;
} AnimObject;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 position;
    unsigned char pad3c[0x56c - 0x3c];
    float height;
    unsigned char firstRange;
    unsigned char secondRange;
    unsigned char pad572[0x59c - 0x572];
    AnimObject *animation;
} Actor;

typedef struct {
    unsigned char pad00[0xc];
    float first;
    float second;
} Thresholds;

extern float func_07CA90(void *);
extern int D_001F45F4;
extern char D_00235050[];
extern void func_10A370(int, Vec3 *, char *, float, float);

void func_0412D0(Actor *actor, const Thresholds *thresholds)
{
    Vec3 position;

    if (thresholds != 0) {
        float start = func_07CA90(actor->animation);
        float first = thresholds->first / 30.0f;
        float end = start + actor->animation->descriptor[2] * (1.0f / 30.0f);
        float second;

        actor->firstRange = start <= first && first < end;
        second = thresholds->second / 30.0f;
        actor->secondRange = start <= second && second < end;
    }

    position.x = actor->position.x;
    position.y = actor->height;
    position.z = actor->position.z;
    func_10A370(D_001F45F4, &position, D_00235050, 1.0471975803375244f,
                1.483529806137085f);
}
