/* RAC5 role
 * Symbol: func_114220
 * Name: UpdateTrailEmitters
 * Kind: descriptive
 * Subsystem: Effects / Particle emitters
 * Confidence: high
 * Behavior: Ages all nodes of an effect by one thirtieth of a second. Each
 *   living node feeds three particle emitters at its position: the number of
 *   particles per step falls with the remaining life, the unused fraction is
 *   kept in the node, and the start delay and the spacing are passed to the
 *   emitter. A node whose time is over is released, removed from the list of
 *   its group and put on the free list, and the group's count is updated.
 * Evidence: The fraction is split with floorf before func_12C008,
 *   func_12E1B8 and func_11A918 are called with the whole count. func_114210
 *   is an empty release function at this address. The rates, intervals and
 *   parameter blocks come from one configuration record. What the effect looks
 *   like in the game is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x114220, LEVEL_21.REL + 0x114220; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x114220 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Node {
    struct Node *next;
    Vec3 position;
    float remaining;
    float phase[3];
} Node;

typedef struct {
    Node *head;
    Node *free;
} NodeList;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    NodeList *nodes;
    int count;
} Group;

typedef struct {
    float duration;
    float rate1;
    float size1[2];
    char params1[0x30];
    float interval1;
    float rate2;
    float size2[2];
    char params2[0x34];
    float interval2;
    float rate3;
    float size3[2];
    char pad94[4];
    char params3[0x38];
    char colors3[0x24];
    float interval3;
} Config;

typedef struct {
    char pad00[8];
    Group *groups;
    char pad0C[0x10];
    int emitter1;
    int emitter2;
    int emitter3;
    int emitter4;
    Config *config;
} Effect;

typedef struct {
    Vec3 position;
    float size[2];
    void *params;
} Burst;

typedef struct {
    Vec3 position;
    float size[2];
    void *params;
    void *colors;
} ColorBurst;

extern float floorf(float value);
extern void func_12C008(int emitter, Burst *burst, int count, float delay, float interval);
extern void func_12E1B8(int emitter, Burst *burst, int count, float delay, float interval);
extern void func_11A918(int emitter, ColorBurst *burst, int count, float delay, float interval);
extern void func_114210(Node *node);

void func_114220(Effect *effect)
{
    Config *config = effect->config;
    int emitter1 = effect->emitter1;
    int emitter2 = effect->emitter2;
    int emitter3 = effect->emitter3;
    Group *group;
    float rate1;
    float interval1;
    float rate2;
    float interval2;
    float rate3;
    float interval3;
    float inverse;
    Burst first;
    Burst second;
    ColorBurst third;

    rate1 = config->rate1;
    interval1 = config->interval1;
    first.size[0] = config->size1[0];
    first.size[1] = config->size1[1];
    first.params = config->params1;
    rate2 = config->rate2;
    interval2 = config->interval2;
    second.size[0] = config->size2[0];
    second.size[1] = config->size2[1];
    second.params = config->params2;
    rate3 = config->rate3;
    interval3 = config->interval3;
    third.size[0] = config->size3[0];
    third.size[1] = config->size3[1];
    third.params = config->params3;
    third.colors = config->colors3;
    inverse = 1.0f / config->duration;
    for (group = effect->groups; group != 0; group = group->next) {
        NodeList *nodes = group->nodes;
        int count = group->count;
        Node **link = &nodes->head;
        Node *node;
        Node *next;

        for (node = *link; node != 0; node = next) {
            next = node->next;
            node->remaining -= 0.033333335f;
            if (node->remaining > 0.0f) {
                float life = node->remaining * inverse;
                float stretch = 1.0f / life;

                first.position = node->position;
                {
                    float interval = interval1 * stretch;
                    float phase = node->phase[0];
                    float total = phase + rate1 * life;
                    float whole = floorf(total);

                    if (whole > 0.0f) {
                        func_12C008(emitter1, &first, (int)whole, (1.0f - phase) * interval, interval);
                        node->phase[0] = total - whole;
                    } else {
                        node->phase[0] = total;
                    }
                }
                second.position = node->position;
                {
                    float interval = interval2 * stretch;
                    float phase = node->phase[1];
                    float total = phase + rate2 * life;
                    float whole = floorf(total);

                    if (whole > 0.0f) {
                        func_12E1B8(emitter2, &second, (int)whole, (1.0f - phase) * interval, interval);
                        node->phase[1] = total - whole;
                    } else {
                        node->phase[1] = total;
                    }
                }
                third.position = node->position;
                {
                    float interval = interval3 * stretch;
                    float phase = node->phase[2];
                    float total = phase + rate3 * life;
                    float whole = floorf(total);

                    if (whole > 0.0f) {
                        func_11A918(emitter3, &third, (int)whole, (1.0f - phase) * interval, interval);
                        node->phase[2] = total - whole;
                    } else {
                        node->phase[2] = total;
                    }
                }
            } else {
                count--;
                func_114210(node);
                *link = next;
                node->next = nodes->free;
                nodes->free = node;
                continue;
            }
            link = &node->next;
        }
        group->count = count;
    }
}
