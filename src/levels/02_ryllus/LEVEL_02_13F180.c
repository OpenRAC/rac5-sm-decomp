/* RAC5 role
 * Symbol: func_13F180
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
 *   on the controller at offset 0x58 of D_0021C0C4. func_140888 fills and
 *   counts the candidates, func_13F008 compares their keys and distances
 *   between lists, and func_144600 stores the target in the agent.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x13F180; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x13F180 */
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

extern Obj *D_0021C0C4;
extern int func_140600(char *object);
extern void func_0830B8(char *record);
extern int func_1444D0(Agent *agent);
extern unsigned int func_140888(Agent *agent, Hit *out, int capacity);
extern int func_13F008(Obj *obj, HitList *lists);
extern void func_144600(char *object, int value);

void func_13F180(Obj *obj, float step)
{
    Controller *controller = D_0021C0C4->controller;
    HitList lists[8];
    int i;
    int j;
    int k;
    unsigned int scans;

    for (i = 0; i < controller->count; i++) {
        Agent *agent = controller->agents[i];

        if ((agent->flags & 6) != 0) {
            if (func_140600((char *)agent) != 0)
                controller->armed_count--;
            func_0830B8((char *)controller->agents[i]);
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

        func_1444D0(agent);
        list->count = func_140888(agent, list->hits, 8);
        list->index = 0;
        list->exhausted = 0;
    }

    scans = 0;
    do {
        int complete = func_13F008(obj, lists);

        ++scans;
        if (complete != 0)
            break;
    } while (scans < 40);

    for (k = 0; k < controller->count; k++) {
        if (lists[k].index < lists[k].count)
            func_144600((char *)controller->agents[k], lists[k].hits[lists[k].index].value);
        else
            func_144600((char *)controller->agents[k], 0);
        controller->agent_class->update(controller->agents[k], step);
    }
}
