/* RAC5 role
 * Symbol: func_114D78
 * Name: UpdateTrailEmitters
 * Kind: descriptive
 * Subsystem: Particles / Trail emitters
 * Confidence: medium
 * Behavior: Walks every group of nodes of an emitter and takes one thirtieth
 *   off the remaining time of each node. While time is left it copies the node
 *   position into three parameter blocks, adds a rate scaled by the remaining
 *   fraction to three stored amounts, and for each whole unit reached starts
 *   that many particles with func_12C008, func_12E1B8 and func_0FB228. A node
 *   whose time is over is passed to func_114D70, unlinked and put on the free
 *   list. The new node count is stored in the group.
 * Evidence: The three calls receive the whole number of floorf, the time
 *   offset of the first particle and the time step between particles, and the
 *   settings block keeps a rate, a radius range, a profile and an interval for
 *   each kind. The visual effect and the role of func_114D70 are not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x114D78, LEVEL_21.REL + 0x114D78; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x114D78 */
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
    Emission a;
    Emission b;
    EmissionWithExtra c;
    Group *group;
    float inverse_lifetime;
    int first = emitter->first_emitter;
    int second = emitter->second_emitter;
    int third = emitter->third_emitter;
    float first_rate;
    float first_step;
    float second_rate;
    float second_step;
    float third_rate;
    float third_step;

    first_rate = settings->first_rate;
    first_step = settings->first_step;
    a.radius_min = settings->first_min;
    a.radius_max = settings->first_max;
    a.profile = settings->first_profile;
    second_rate = settings->second_rate;
    second_step = settings->second_step;
    b.radius_min = settings->second_min;
    b.radius_max = settings->second_max;
    b.profile = settings->second_profile;
    third_rate = settings->third_rate;
    third_step = settings->third_step;
    c.common.radius_min = settings->third_min;
    c.common.radius_max = settings->third_max;
    c.common.profile = settings->third_profile;
    c.extra = settings->third_extra;
    inverse_lifetime = 1.0f / settings->lifetime;

    for (group = emitter->groups; group != 0; group = group->next) {
        Lists *lists = group->nodes;
        int count = group->count;
        Node **link;
        Node *node;
        Node *next;

        link = &lists->active;
        for (node = *link; node != 0; node = next) {
            next = node->next;
            node->remaining -= 0.033333335f;
            if (node->remaining > 0.0f) {
                float remaining = node->remaining * inverse_lifetime;
                float inverse = 1.0f / remaining;

                a.position = node->position;
                {
                    float step = first_step * inverse;
                    float phase = node->phase[0];
                    float advance = phase + first_rate * remaining;
                    float whole = floorf(advance);

                    if (whole > 0.0f) {
                        func_12C008(first, &a, (int)whole, (1.0f - phase) * step, step);
                        node->phase[0] = advance - whole;
                    } else {
                        node->phase[0] = advance;
                    }
                }

                b.position = node->position;
                {
                    float step = second_step * inverse;
                    float phase = node->phase[1];
                    float advance = phase + second_rate * remaining;
                    float whole = floorf(advance);

                    if (whole > 0.0f) {
                        func_12E1B8(second, &b, (int)whole, (1.0f - phase) * step, step);
                        node->phase[1] = advance - whole;
                    } else {
                        node->phase[1] = advance;
                    }
                }

                c.common.position = node->position;
                {
                    float step = third_step * inverse;
                    float phase = node->phase[2];
                    float advance = phase + third_rate * remaining;
                    float whole = floorf(advance);

                    if (whole > 0.0f) {
                        func_0FB228(third, &c, (int)whole, (1.0f - phase) * step, step);
                        node->phase[2] = advance - whole;
                    } else {
                        node->phase[2] = advance;
                    }
                }
            } else {
                count--;
                func_114D70(node);
                *link = next;
                node->next = lists->free;
                lists->free = node;
                continue;
            }
            link = &node->next;
        }
        group->count = count;
    }
}
