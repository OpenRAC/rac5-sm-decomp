/* RAC5 role
 * Symbol: func_12FE08
 * Name: AdvancePathWalker
 * Kind: descriptive
 * Subsystem: Paths / Rails
 * Confidence: high
 * Behavior: Adds a distance to the position of a walker inside its current
 *   path segment and steps over as many segments as needed, forward or
 *   backward. At the ends it wraps around when looping is on, otherwise it
 *   stops at the end of the last or the start of the first segment. With
 *   callbacks on, a forward walk calls every callback node of each segment it
 *   enters.
 * Evidence: Segments are 0x38 bytes with their length at 0x2C and a list of
 *   callback nodes at 0x34; the accepted caller of the same module passes the
 *   walker and path of a rail with a per-frame step. An index of -1 marks a
 *   walker that has not started; the meaning of the callbacks is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x12FE08, LEVEL_21.REL + 0x12FE08; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x12FE08 */
typedef struct Node Node;
typedef struct Segment Segment;

struct Node {
    Node *next;
    int pad_04;
    void (*enter)(Node *node, Segment *segment);
};

struct Segment {
    char pad_00[0x2C];
    float length;
    char pad_30[4];
    Node *nodes;
};

typedef struct {
    Segment *segments;
    int count;
} Path;

typedef struct {
    int index;
    float position;
} Walker;

static __inline__ void Enter(Segment *segment)
{
    Node *node;

    for (node = segment->nodes; node != 0; node = node->next)
        node->enter(node, segment);
}

void func_12FE08(Walker *walker, Path *path, float distance, int loop, int callbacks)
{
    Segment *segments = path->segments;
    int count = path->count;
    float position = walker->position + distance;
    int index = walker->index;

    if (distance > 0.0f) {
        int last = count - 2;

        if (index == -1) {
            index = 0;
            if (callbacks)
                Enter(&segments[0]);
        }
        for (;;) {
            float length = segments[index].length;

            if (position < length)
                break;
            position -= length;
            if (index == last) {
                if (loop) {
                    index = 0;
                } else {
                    position = length;
                    break;
                }
            } else {
                index++;
            }
            if (callbacks)
                Enter(&segments[index]);
        }
    } else {
        while (!(position > 0.0f)) {
            if (index <= 0) {
                if (loop) {
                    index = count - 2;
                } else {
                    position = 0.0f;
                    break;
                }
            } else {
                index--;
            }
            position += segments[index].length;
        }
    }
    walker->index = index;
    walker->position = position;
}
