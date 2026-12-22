/* RAC5 role
 * Symbol: func_14A200
 * Name: UpdateAgentController
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Runs one step of the agent controller. It removes agents whose
 *   finished flags are set, filling each gap with the last one, gathers up to
 *   eight target candidates for every remaining agent, repeats a pass that
 *   settles conflicts between the agents' first choices up to 40 times, stores
 *   the chosen target or none in each agent, and calls the class update of
 *   every agent with the time step.
 * Evidence: It is the update method of the AgentController class and works
 *   on the controller at offset 0x58 of D_0024FFC4. func_14B9B8 fills and
 *   counts the candidates, func_14A088 compares their keys and distances
 *   between lists, and func_14F730 stores the target in the agent.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x14A200; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x14A200 */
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

extern Obj *D_0024FFC4;
extern int func_14B730(char *object);
extern void func_084758(char *record);
extern int func_14F600(Agent *agent);
extern unsigned int func_14B9B8(Agent *agent, Hit *out, int capacity);
extern int func_14A088(Obj *obj, HitList *lists);
extern void func_14F730(char *object, int value);

void func_14A200(Obj *obj, float step)
{
    Controller *controller = D_0024FFC4->controller;
    HitList lists[8];
    int i;
    int j;
    int k;
    unsigned int scans;

    for (i = 0; i < controller->count; i++) {
        Agent *agent = controller->agents[i];

        if ((agent->flags & 6) != 0) {
            if (func_14B730((char *)agent) != 0)
                controller->armed_count--;
            func_084758((char *)controller->agents[i]);
            controller->count--;
            if (i != controller->count) {
                controller->agents[i] = controller->agents[controller->count];
                i--;
            }
        }
    }

    for (j = 0; j < controller->count; j++) {
        Agent *agent = controller->agents[j];
        HitList *list = &lists[j];

        func_14F600(agent);
        list->count = func_14B9B8(agent, list->hits, 8);
        list->index = 0;
        list->exhausted = 0;
    }

    scans = 0;
    do {
        int complete = func_14A088(obj, lists);

        ++scans;
        if (complete != 0)
            break;
    } while (scans < 40);

    for (k = 0; k < controller->count; k++) {
        if (lists[k].index < lists[k].count)
            func_14F730((char *)controller->agents[k], lists[k].hits[lists[k].index].value);
        else
            func_14F730((char *)controller->agents[k], 0);
        controller->agent_class->update(controller->agents[k], step);
    }
}
