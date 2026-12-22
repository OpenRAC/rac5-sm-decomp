/* RAC5 role
 * Symbol: func_03FF48
 * Name: MapTransitionTime
 * Kind: descriptive
 * Subsystem: Animation / Blending
 * Confidence: medium
 * Behavior: Maps the current time of an animation to the matching time in
 *   its partner. The two table entries must carry the two given ids in either
 *   order; otherwise, or with a negative index, it returns 0. Before the
 *   source start time the result scales with the elapsed fraction of the
 *   partner's start time; after it, the result is the partner's start time
 *   plus the elapsed time since the source start.
 * Evidence: func_05EB30 supplies the time of the animation, and the start
 *   and end frames of 28-byte table entries are divided by 30. The use of the
 *   result by the caller is still unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x03FF48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x03FF48 */
typedef struct {
    char pad00[8];
    int id;
    float startFrame;
    float endFrame;
    char pad14[8];
} FrameRange;

extern float func_05EB30(void *animation);

float func_03FF48(int first, int second, int left, int right, void *animation, FrameRange *ranges)
{
    int from;
    int to;
    float time;
    float start;
    float length;

    if (left < 0 || right < 0)
        return 0.0f;

    if (second == ranges[left].id) {
        if (first == ranges[right].id) {
            from = right;
            to = left;
        } else {
            return 0.0f;
        }
    } else if (second == ranges[right].id && first == ranges[left].id) {
        from = left;
        to = right;
    } else {
        return 0.0f;
    }

    time = func_05EB30(animation);
    start = ranges[from].startFrame / 30.0f;
    if (time < start)
        return ranges[to].startFrame / 30.0f * (time / start);

    length = ranges[from].endFrame / 30.0f - start;
    return ranges[to].startFrame / 30.0f + length * ((time - start) / length);
}
