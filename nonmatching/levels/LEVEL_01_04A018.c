/* USA LEVEL_01.REL:0x04A018, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 260/304 bytes, 70 differing words, first difference +0x4.
 * Isolated links reproduced the complete body at 0/20 placements.
 * Reopen: Recover the mixed divide padding and paired index calculations while preserving the evaluation order. Resolve the unowned stack-adjustment tail at all placements.
 * No matching credit.
 */
typedef struct {
    unsigned char pad00[8];
    int id;
    float startFrame;
    float endFrame;
    unsigned char pad14[8];
} FrameRange;

extern float func_07CA90(void *);

float func_04A018(int first, int second, int left, int right, void *animation,
                  const FrameRange *ranges)
{
    const FrameRange *source;
    const FrameRange *destination;
    float time;
    float start;
    float end;

    if (left < 0 || right < 0)
        return 0.0f;

    if (ranges[left].id == second && ranges[right].id == first) {
        source = &ranges[right];
        destination = &ranges[left];
    } else if (ranges[right].id == second && ranges[left].id == first) {
        source = &ranges[left];
        destination = &ranges[right];
    } else {
        return 0.0f;
    }

    time = func_07CA90(animation);
    start = source->startFrame / 30.0f;
    if (time < start)
        return (time / start) * (destination->startFrame / 30.0f);

    end = source->endFrame / 30.0f - start;
    return destination->startFrame / 30.0f + end * ((time - start) / end);
}
