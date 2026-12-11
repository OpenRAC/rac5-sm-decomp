/* USA LEVEL_15:12FE08, 404-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 424
 * bytes, 25 of 101 words. No matching credit.
 * Remaining issue: loop layout. Retail's forward walk has its exit region
 * moved to the bottom without the copy that jump threading places before
 * the loop; with the segment count in a local, that region is exactly at
 * the 20-instruction copy limit and is duplicated (444 bytes). Reading the
 * count through the path avoids the copy but reloads it every iteration;
 * this form keeps it in a register, with the increment after the test.
 * Reopen with an exit region of a different size that later passes reduce.
 */
typedef struct Node Node;
typedef struct Seg {
    char pad0[0x2C];
    float length;
    char pad1[4];
    Node *nodes;
} Seg;
struct Node {
    Node *next;
    int pad;
    void (*fn)(Node *, Seg *);
};
typedef struct Path {
    Seg *segs;
    int count;
} Path;
typedef struct Walker {
    int index;
    float pos;
} Walker;

static __inline__ void RunNodes(Seg *s)
{
    Node *n;
    for (n = s->nodes; n; n = n->next)
        n->fn(n, s);
}

void func_12FE08(Walker *w, Path *path, int loop, int callbacks, float delta)
{
    Seg *segs = path->segs;
    int count = path->count;
    float pos = w->pos + delta;
    int i = w->index;

    if (delta > 0.0f) {
        if (i == -1) {
            i = 0;
            if (callbacks)
                RunNodes(&segs[0]);
        }
        while (!(pos < segs[i].length)) {
            pos -= segs[i].length;
            if (i != count - 2) {
                i++;
            } else if (loop) {
                i = 0;
            } else {
                pos = segs[i].length;
                break;
            }
            if (callbacks)
                RunNodes(&segs[i]);
        }
    } else {
        while (!(pos > 0.0f)) {
            if (i > 0) {
                i--;
            } else if (loop) {
                i = count - 2;
            } else {
                pos = 0.0f;
                break;
            }
            pos += segs[i].length;
        }
    }
    w->pos = pos;
    w->index = i;
}
