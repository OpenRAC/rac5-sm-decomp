/* USA LEVEL_03.REL 0x0970D8. Unaccepted reconstruction.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link 252/296 bytes, 74 differing words.
 * First differing word +0x0.
 * Standalone comparison covers 9 placements using the representative local bindings.
 * Reopen when evidence supports this next step.
 * Reconcile the three-argument wrapper and return contract and confirm the three list/global bindings and range-mode live ranges.
 */
/* Finds the segment data and remaining count for the requested offset. */
typedef struct Segment {
    struct Segment *parent;
    char pad04[8];
    unsigned short start;
    unsigned short length;
    char pad10[2];
    unsigned char depth;
    unsigned char index;
} Segment;

typedef struct {
    char pad00[8];
    unsigned short stride;
} Descriptor;

typedef struct {
    char pad00[8];
    unsigned char *data;
} Store;

typedef struct {
    void *first;
    void *sentinel;
    void *end;
} List;

extern Store *D_002B3110;
extern List D_002B311C;
extern List D_002B3130;

unsigned char *func_0970D8(unsigned int *remaining, Segment *segment,
                           const Descriptor *desc)
{
    unsigned int requested = segment->index + 1;
    unsigned int stride = desc->stride;
    unsigned int from = segment->parent->start;
    unsigned int length = segment->parent->length;
    unsigned int base;
    int available;

    if (segment->parent != segment && from + length != requested) {
        base = from + length;
    } else {
        switch (segment->depth) {
        case 0:
            available = D_002B3110 != 0;
            break;
        case 1:
            available = D_002B311C.end == &D_002B311C.sentinel &&
                        D_002B3110 != 0;
            break;
        case 2:
            available = D_002B3130.end == &D_002B3130.sentinel &&
                        D_002B3130.first == &D_002B311C.sentinel &&
                        D_002B3110 != 0;
            break;
        default:
            available = 0;
            break;
        }
        if (!available) {
            *remaining = 0;
            return 0;
        }
        base = 0;
    }

    *remaining = requested - base;
    return D_002B3110->data + stride * base;
}
