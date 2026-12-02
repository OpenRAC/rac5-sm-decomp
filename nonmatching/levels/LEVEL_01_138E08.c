/* USA LEVEL_01:138E08 under pinned / gnu-ee-trial (-quiet -O2 -G0).
 * 484 of 492 bytes, 53 differing words from +0x8.
 * Reopen after reconciling the count returned by the eight-entry query with
 * the accepted wrapper and verifying the controller's count producers.
 */

/* Agent controller update. The query uses a bounded, per-agent result list. */
typedef struct {
    char pad_00[0x64];
    unsigned int flags;
} Agent;

typedef struct {
    int value;
    float distance;
} Hit;

typedef struct {
    Hit hits[8];
    unsigned int count;
    unsigned int index;
    unsigned char exhausted;
    char pad_49[3];
} HitList;

typedef char HitListSize[(sizeof(HitList) == 0x4C) ? 1 : -1];

typedef struct {
    char pad_00[0x1C];
    void (*update)(Agent *, float);
} AgentClass;

typedef struct {
    Agent *agents[8];
    AgentClass *agent_class;
    unsigned char count;
    unsigned char limit;
    unsigned char armed_count;
} Controller;

typedef struct {
    char pad_00[0x58];
    Controller *controller;
} Obj;

extern Obj *D_00207104;
extern int func_13A288(char *object);
extern void func_07C7D0(char *record);
extern int func_13E158(Agent *agent);
extern unsigned int func_13A510(Agent *agent, Hit *out, int capacity);
extern int func_138C90(Obj *obj, HitList *lists);
extern void func_13E288(char *object, int value);

void func_138E08(Obj *obj, float step)
{
    Controller *controller = D_00207104->controller;
    HitList lists[8];
    int i;
    unsigned int scans;

    i = 0;
    if (controller->count != 0) {
        do {
            Agent *agent = controller->agents[i];

            if ((agent->flags & 6) != 0) {
                if (func_13A288((char *)agent) != 0)
                    --controller->armed_count;
                func_07C7D0((char *)controller->agents[i]);
                --controller->count;
                if (i != controller->count) {
                    controller->agents[i] = controller->agents[controller->count];
                    --i;
                }
            }
            ++i;
        } while (i < controller->count);
    }

    for (i = 0; i < controller->count; ++i) {
        Agent *agent = controller->agents[i];
        HitList *list = &lists[i];

        func_13E158(agent);
        list->count = func_13A510(agent, list->hits, 8);
        list->index = 0;
        list->exhausted = 0;
    }

    scans = 0;
    do {
        int complete = func_138C90(obj, lists);
        ++scans;
        if (complete != 0)
            break;
    } while (scans < 40);

    for (i = 0; i < controller->count; ++i) {
        HitList *list = &lists[i];

        if (list->index < list->count)
            func_13E288((char *)controller->agents[i], list->hits[list->index].value);
        else
            func_13E288((char *)controller->agents[i], 0);
        controller->agent_class->update(controller->agents[i], step);
    }
}
