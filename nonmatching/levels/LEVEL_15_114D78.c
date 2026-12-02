/* USA LEVEL_15.REL:0x114D78, 880 bytes.
 * Advance three particle emission accumulators or transfer expired nodes to the free list.
 * gnu-ee-trial-divpad links 840 bytes with 199 differing words from +0x8.
 * Track the node lifetime and emission samples across the three floorf calls.
 */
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
    Node *active;
    Node *free;
} Lists;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    Lists *nodes;
    int count;
} Group;

typedef struct {
    float lifetime, first_rate, first_min, first_max;
    unsigned char first_profile[0x30];
    float first_step, second_rate, second_min, second_max;
    unsigned char second_profile[0x34];
    float second_step, third_rate, third_min, third_max;
    unsigned char third_profile[0x1C];
    unsigned char third_extra[0x1C];
    float third_step;
} Settings;

typedef struct {
    char pad00[8];
    Group *groups;
    char pad0C[0x10];
    int first_emitter, second_emitter, third_emitter;
    char pad28[4];
    const Settings *settings;
} Emitter;

typedef struct {
    Vec3 position;
    float radius_min, radius_max;
    const void *profile;
} Emission;

typedef struct {
    Emission common;
    const void *extra;
} EmissionWithExtra;

extern float floorf(float value);
extern void func_12C008(int emitter, const Emission *params, int count,
                        float position, float step);
extern void func_12E1B8(int emitter, const Emission *params, int count,
                        float position, float step);
extern void func_0FB228(int emitter, const EmissionWithExtra *params, int count,
                        float position, float step);
extern void func_114D70(Node *node);

void func_114D78(Emitter *emitter)
{
    const Settings *settings = emitter->settings;
    int first = emitter->first_emitter;
    int second = emitter->second_emitter;
    int third = emitter->third_emitter;
    Group *group = emitter->groups;
    Emission a, b;
    EmissionWithExtra c;
    float first_rate = settings->first_rate;
    float second_rate = settings->second_rate;
    float third_rate = settings->third_rate;
    float first_step = settings->first_step;
    float second_step = settings->second_step;
    float third_step = settings->third_step;
    float inverse_lifetime = 1.0f / settings->lifetime;

    a.radius_min = settings->first_min;
    a.radius_max = settings->first_max;
    a.profile = settings->first_profile;
    b.radius_min = settings->second_min;
    b.radius_max = settings->second_max;
    b.profile = settings->second_profile;
    c.common.radius_min = settings->third_min;
    c.common.radius_max = settings->third_max;
    c.common.profile = settings->third_profile;
    c.extra = settings->third_extra;

    for (; group != 0; group = group->next) {
        Lists *lists = group->nodes;
        Node **link = &lists->active;
        Node *node = *link;
        int count = group->count;

        while (node != 0) {
            Node *next = node->next;

            node->remaining -= 1.0f / 30.0f;
            if (0.0f < node->remaining) {
                float remaining = node->remaining * inverse_lifetime;
                float inverse_remaining = 1.0f / remaining;
                float phase, advance, whole, step;

                a.position = node->position;
                phase = node->phase[0];
                advance = phase + first_rate * remaining;
                step = first_step * inverse_remaining;
                whole = floorf(advance);
                if (0.0f < whole) {
                    func_12C008(first, &a, (int)whole, (1.0f - phase) * step, step);
                    advance -= whole;
                }
                node->phase[0] = advance;

                b.position = node->position;
                phase = node->phase[1];
                advance = phase + second_rate * remaining;
                step = second_step * inverse_remaining;
                whole = floorf(advance);
                if (0.0f < whole) {
                    func_12E1B8(second, &b, (int)whole, (1.0f - phase) * step, step);
                    advance -= whole;
                }
                node->phase[1] = advance;

                c.common.position = node->position;
                phase = node->phase[2];
                advance = phase + third_rate * remaining;
                step = third_step * inverse_remaining;
                whole = floorf(advance);
                if (0.0f < whole) {
                    func_0FB228(third, &c, (int)whole, (1.0f - phase) * step, step);
                    advance -= whole;
                }
                node->phase[2] = advance;
                link = &node->next;
            } else {
                count--;
                func_114D70(node);
                *link = next;
                node->next = lists->free;
                lists->free = node;
            }
            node = next;
        }
        group->count = count;
    }
}
