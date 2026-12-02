/* USA LEVEL_15 and LEVEL_21 at 0x114590. Measured 2 December 2026.
 * gnu-ee-trial-divpad, gnu-ee-trial assembler, -quiet -O2 -G0.
 * Linked 904 of 944 bytes at each placement.
 * 215 differing words, first at +0xC.
 * Reopen after the following review.
 * Recover the stack alignment and the extended emission record from the two
 * wider emitter helpers.
 */

/* Advances the node timers and emits the three configured timed effects.
 * Expired nodes are returned to the group's free list. */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Node {
    struct Node *next;
    Vec3 position;
    float remaining;
    float phase[3];
    Vec3 direction;
    float extra;
} Node;

typedef struct {
    Node *head;
    Node *free;
} NodeLists;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    NodeLists *lists;
    int activeCount;
} Group;

typedef struct {
    float duration;
    float rate1;
    float cap1a;
    float cap1b;
    char params1[0x30];
    float interval1;
    float rate2;
    float cap2a;
    float cap2b;
    char params2[0x34];
    float interval2;
    float rate3;
    float cap3a;
    float cap3b;
    char pad94[4];
    char params3[0x38];
    char params4[0x24];
    float interval3;
} EffectConfig;

typedef struct {
    char pad00[8];
    Group *groups;
    char pad0C[0x10];
    int handle1;
    int handle2;
    int handle3;
    int handle4;
    const EffectConfig *config;
} Effect;

typedef struct {
    Vec3 position;
    float capA;
    float capB;
    Vec3 direction;
    float extra;
    const void *parameters;
} Burst;

typedef struct {
    Vec3 position;
    float capA;
    float capB;
    const void *parameters;
    const void *otherParameters;
} ThirdBurst;

extern float floorf(float);
extern void func_12C610(int handle, Burst *burst, int count, float delay, float interval);
extern void func_12E7C0(int handle, Burst *burst, int count, float delay, float interval);
extern void func_11A918(int handle, ThirdBurst *burst, int count, float delay, float interval);
extern void func_114218(Node *node);

void func_114590(Effect *effect)
{
    const EffectConfig *cfg = effect->config;
    Group *group = effect->groups;
    int handle1 = effect->handle1;
    int handle2 = effect->handle2;
    int handle3 = effect->handle3;
    float rate1 = cfg->rate1;
    float rate2 = cfg->rate2;
    float rate3 = cfg->rate3;
    float interval1 = cfg->interval1;
    float interval2 = cfg->interval2;
    float interval3 = cfg->interval3;
    Burst first;
    Burst second;
    ThirdBurst third;
    float invDuration;

    first.capA = cfg->cap1a;
    first.capB = cfg->cap1b;
    first.parameters = cfg->params1;
    second.capA = cfg->cap2a;
    second.capB = cfg->cap2b;
    second.parameters = cfg->params2;
    third.capA = cfg->cap3a;
    third.capB = cfg->cap3b;
    third.parameters = cfg->params3;
    third.otherParameters = cfg->params4;
    invDuration = 1.0f / cfg->duration;

    for (; group; group = group->next) {
        NodeLists *lists = group->lists;
        Node **link = &lists->head;
        Node *node = *link;
        int count = group->activeCount;

        while (node) {
            Node *next = node->next;
            float remaining = node->remaining - 0.033333335f;

            node->remaining = remaining;
            if (remaining > 0.0f) {
                float fraction = remaining * invDuration;
                float invFraction = 1.0f / fraction;
                float phase;
                float total;
                float whole;
                float interval;

                first.position = node->position;
                first.direction = node->direction;
                first.extra = node->extra;
                phase = node->phase[0];
                total = phase + rate1 * fraction;
                interval = interval1 * invFraction;
                whole = floorf(total);
                if (whole > 0.0f) {
                    func_12C610(handle1, &first, (int)whole, (1.0f - phase) * interval, interval);
                    total -= whole;
                }
                node->phase[0] = total;

                second.position = node->position;
                second.direction = node->direction;
                second.extra = node->extra;
                phase = node->phase[1];
                total = phase + rate2 * fraction;
                interval = interval2 * invFraction;
                whole = floorf(total);
                if (whole > 0.0f) {
                    func_12E7C0(handle2, &second, (int)whole, (1.0f - phase) * interval, interval);
                    total -= whole;
                }
                node->phase[1] = total;

                third.position = node->position;
                phase = node->phase[2];
                total = phase + rate3 * fraction;
                interval = interval3 * invFraction;
                whole = floorf(total);
                if (whole > 0.0f) {
                    func_11A918(handle3, &third, (int)whole, (1.0f - phase) * interval, interval);
                    total -= whole;
                }
                node->phase[2] = total;
                link = &node->next;
            } else {
                --count;
                func_114218(node);
                *link = next;
                node->next = lists->free;
                lists->free = node;
            }
            node = next;
        }
        group->activeCount = count;
    }
}
