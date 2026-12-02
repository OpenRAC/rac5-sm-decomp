/* Initialize the controller and choose its difficulty timer. */

typedef struct {
    unsigned char reserved_00[0x40];
    void *type;
    unsigned char reserved_44[0x20];
    unsigned int flags;
} LinkedActor;

typedef struct {
    unsigned int first;
    unsigned int second;
    unsigned int third;
    unsigned int fourth;
} Links;

typedef struct {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char substate;
    unsigned char reserved_47[0x54 - 0x47];
    Links *links;
    unsigned char reserved_58[0x18];
    float timer;
} Controller;

typedef struct {
    unsigned int difficulty;
    float timer;
} Setting;

extern unsigned char *D_001F5994;
extern unsigned char *D_001E2EAC;
extern unsigned char D_001E506C;
extern Setting D_002110A8[];
extern void func_091190(int limit, int first, int second);

static __inline__ int rebase(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = (unsigned int)(D_001F5994 + *slot);
    return 1;
}

static __inline__ int rebase_live_actor(unsigned int *slot)
{
    LinkedActor *actor;

    if (*slot == 0)
        return 0;
    actor = (LinkedActor *)(D_001F5994 + *slot);
    if (actor->type == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)actor;
    return 1;
}

int func_17C570(Controller *actor)
{
    Links *links = actor->links;
    unsigned int i;

    if (!rebase(&links->first) || !rebase_live_actor(&links->second)
        || !rebase_live_actor(&links->third) || !rebase_live_actor(&links->fourth))
        return 0;

    ((LinkedActor *)links->fourth)->flags |= 0x10;
    actor->substate = 0;

    if (D_001E2EAC[0x10513] != 0) {
        for (i = 0; (float)i < 2.0f; ++i) {
            if (D_001E2EAC[0x10512] == D_002110A8[i].difficulty) {
                float timer = D_002110A8[i].timer;
                actor->state = 1;
                actor->timer = timer;
            }
        }
    }

    if (D_001E506C != 0)
        func_091190(0, 0xC0000, 0);
    return 1;
}
