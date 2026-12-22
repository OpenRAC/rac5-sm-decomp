/* RAC5 role
 * Symbol: func_106200
 * Name: UpdateScenePoses
 * Kind: inferred
 * Subsystem: Core / Lightweight entities
 * Confidence: medium
 * Behavior: Walks every list of a scene and every entity in it. An entity
 *   with its notify byte set sends a notification around its position, with a
 *   radius of 200 times the smaller of one and its range over 30. Any other
 *   entity gets its pose evaluated: eight bone rotations are applied, two
 *   bones are scaled, the output handle is stored, and the pose callback of
 *   its current state is called when there is one.
 * Evidence: func_0702B8 is ANIM_Begin, func_06D880 is the accepted animator
 *   update, func_0FF5C0 applies the half-angle bone rotations, and func_133AC8
 *   delivers a notification within a range. D_0016FD68 is indexed by class and
 *   then by state. The names of the entity classes are not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x106200, LEVEL_21.REL + 0x106200; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x106200 */
typedef struct Entity Entity;
typedef struct {
    void (*init)(Entity *);
    void (*update)(Entity *);
    char pad08[0xC];
    void (*post_pose)(Entity *);
    char pad18[4];
} StateCallbacks;

typedef struct {
    StateCallbacks *states;
    char pad04[4];
} ClassCallbacks;

typedef struct {
    char pad00[0xB8];
    char *input;
    int output;
} PoseContext;

typedef struct {
    char pad00[0x18];
    float yaw;
    char pad1C[8];
    float pitch;
    char pad28[8];
} Owner;

typedef struct {
    char bytes[0xCC];
} Anim;

typedef struct {
    char bytes[0x250];
} Cfg;

typedef struct {
    char pad00[0x18];
    float value;
    char pad1C[0x14];
} Transform;

typedef struct {
    int index;
    char pad04[0x18];
} ScaleSlot;

typedef struct {
    float value;
    char pad04[4];
} Scale;

struct Entity {
    Entity *next;
    int state;
    char pad08;
    unsigned char notify;
    char pad0A[0xB6];
    float point[3];
    char padCC[0x198];
    float range;
    char pad268[0x10];
    Owner owners[8];
    Scale scale[2];
    char pad408[0x28];
    int *class_data;
    char pad434[4];
    PoseContext *pose;
};

typedef struct List {
    struct List *next;
    char pad04[8];
    Entity **first;
} List;

typedef struct {
    char pad00[8];
    List *list;
} Scene;

extern char *D_0014AEF4[];
extern char D_001838B0[];
extern int D_00183860;
extern Cfg D_002EE440[8];
extern Anim D_002ED2E8[8];
extern Transform D_001858B0[];
extern const ScaleSlot D_0016FCE8[2];
extern ClassCallbacks D_0016FD68[];
extern const char D_0016FC68[];

extern float fabsf(float);
extern void func_133AC8(const float *, int, int, int, float);
extern void func_0702B8(void);
extern void func_06D880(PoseContext *);
extern void func_0FF5C0(Owner *, Anim *, Cfg *, char *);
extern void func_070308(void);

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void PostPose(Entity *e)
{
    ClassCallbacks *c = &D_0016FD68[*e->class_data];
    StateCallbacks *st = &c->states[e->state];

    if (st->post_pose)
        st->post_pose(e);
}

void func_106200(Scene *scene)
{
    List *list;
    Entity *e;
    int i;

    for (list = scene->list; list; list = list->next) {
        for (e = *list->first; e; e = e->next) {
            if (e->notify) {
                func_133AC8(e->point, (int)D_0016FC68, 0x10, 0x10, Min(e->range * (1.0f / 30.0f), 1.0f) * 200.0f);
            } else {
                PoseContext *pose = e->pose;

                D_0014AEF4[0] = pose->input;
                func_0702B8();
                func_06D880(pose);
                for (i = 0; i < 8; i++)
                    func_0FF5C0(&e->owners[i], &D_002ED2E8[i], &D_002EE440[i], (char *)D_001858B0);
                for (i = 0; i < 2; i++) {
                    Transform *t = &D_001858B0[D_0016FCE8[i].index];

                    t->value *= e->scale[i].value;
                }
                func_070308();
                pose->output = D_00183860;
                D_0014AEF4[0] = D_001838B0;
                PostPose(e);
            }
        }
    }
}
