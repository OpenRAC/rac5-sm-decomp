/* RAC5 role
 * Symbol: func_066528
 * Name: UpdateTrail
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Walks back from the head of a 12-node ring. Each node moves by
 *   its velocity, grows by 0.01 and fades by 0.04 down to 0, and its vertical
 *   speed drops. The walk stops when the last node is reached, when the
 *   segment test at one of two marked places reports a hit, or when a node is
 *   50 units below a reference height; in that case the ring is cut there, or
 *   reset when it was the head. Then removes attached objects in state 1 from
 *   a list and moves the others to the last node when a flag is set.
 * Evidence: func_0667A8 sweeps a node along a segment and reports a hit,
 *   func_065428 resets the record, and func_0189F8 returns the vector used as
 *   the reference height. What the trail shows in the game is not identified.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x066528; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x066528 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Node {
    Vec3 pos;
    Vec3 vel;
    char pad_18[4];
    float alpha;
    float width;
} Node;

typedef struct Attached {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[9];
    unsigned char state;
} Attached;

typedef struct Trail {
    Node nodes[12];
    char pad_1B0[0x24];
    Attached *attached[8];
    char pad_1F4[0xD];
    unsigned char follow;
    char pad_202;
    unsigned char mark;
    unsigned char head;
    unsigned char tail;
    unsigned char length;
    char pad_207[2];
    unsigned char attachedCount;
} Trail;

extern Vec3 *func_0189F8(void);
extern int func_0667A8(Trail *o, int previous, int current, int index);
extern void func_065428(Trail *o);

static __inline__ void Add3(Vec3 *v, Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Copy3(Vec3 *v, Vec3 *a)
{
    v->x = a->x;
    v->y = a->y;
    v->z = a->z;
}

static __inline__ float *MaxRef(float *a, float *b)
{
    return *b < *a ? a : b;
}

static __inline__ void StepNodes(Trail *o)
{
    int cur;
    int prev;
    unsigned char n;
    Node *node;
    float low;
    float alpha;

    prev = 0xFF;
    n = 0;
    cur = o->head;
    for (;;) {
        node = &o->nodes[cur];
        Add3(&node->pos, &node->vel);
        node->width += 0.01f;
        low = 0.0f;
        alpha = node->alpha + -0.04f;
        node->alpha = *MaxRef(&low, &alpha);
        if (node->pos.y < func_0189F8()->y + -50.0f)
            break;
        node->vel.y -= 0.05555556f;
        if (cur == o->tail) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 78 of 159 words differ */
                func_0667A8(o, prev, cur, n);
                return;
            } while (0);
        }
        if (n == o->mark || n == o->length - 2) {
            if (func_0667A8(o, prev, cur, n) != 0)
                return;
        }
        prev = cur;
        cur = (cur + 11) % 12;
        n++;
    }
    if (cur == o->head) {
        func_065428(o);
    } else {
        o->tail = (cur + 1) % 12;
        o->length = n;
    }
}

void func_066528(Trail *o)
{
    Node *tail;
    Attached *object;
    unsigned int i;

    StepNodes(o);
    tail = &o->nodes[o->tail];
    for (i = 0; i < o->attachedCount; i++) {
        object = o->attached[i];
        if (object->state == 1) {
            o->attachedCount--;
            o->attached[i] = o->attached[o->attachedCount];
            o->attached[o->attachedCount] = object;
            i--;
        } else if (o->follow != 0) {
            Copy3(&object->pos, &tail->pos);
        }
    }
}
