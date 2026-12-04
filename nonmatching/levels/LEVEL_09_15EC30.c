/* LEVEL_09:0x15EC30, 648 bytes. Changes an actor's state and updates its pose. */
struct Resource {
    unsigned char data[0x68];
};

struct StateData {
    float targetX;
    float targetZ;
    int field08;
    int field0C;
    unsigned char pad10[0xC];
    float rate;
    int field20;
    int field24;
};

struct ActorTemp {
    unsigned short slot;
    unsigned char pad02;
    unsigned char resourceIndex;
    unsigned char pad04[0x30];
    unsigned char pad34[6];
    unsigned char previous09;
};

typedef struct Obj {
    unsigned char pad00[0x20];
    float axisX;
    unsigned char pad24[4];
    float axisZ;
    unsigned char pad2C[4];
    float positionX;
    unsigned char pad34[4];
    float positionZ;
    unsigned char pad3C[9];
    unsigned char state;
    unsigned char poseFlag;
    unsigned char pad47[0xD];
    struct StateData *data;
    struct ActorTemp *temp;
    unsigned char pad5C[8];
    unsigned int flags;
    int target;
    unsigned char pad6C[4];
    float timer;
} Obj;

extern struct Resource D_00216E78[];
extern void func_0797A8(Obj *actor, unsigned int index, float blend,
                        int first, int second, float rate);
extern void func_15F4C8(Obj *actor);
extern void func_091FB0(struct Resource *resource, unsigned int index);

void func_15EC30(Obj *actor, unsigned char state)
{
    struct StateData *data = actor->data;
    struct ActorTemp *tmp = actor->temp;
    unsigned short slot;
    unsigned char previous;

    if (actor->state == state)
        return;

    switch (state) {
    case 4:
        func_0797A8(actor, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 5:
        func_15F4C8(actor);
        func_0797A8(actor, 12, 0.125f, 0, 1, 0.0f);
        actor->poseFlag = 0;
        break;
    case 6:
        func_0797A8(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 7:
        actor->poseFlag = 0;
        func_0797A8(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
    case 9:
        data->field0C = 0;
        data->rate = 0.0f;
        data->field24 = 0;
        data->field20 = 0;
        data->field08 = 0;
        actor->poseFlag = 0;
        func_0797A8(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 10:
        data->rate = 0.0f;
        data->field24 = 0;
        data->field20 = 0;
        data->field08 = 0;
        data->field0C = 0;
        func_0797A8(actor, 5, 0.125f, 0, 1, data->rate);
        actor->poseFlag = 0;
        break;
    case 11:
        previous = actor->state;
        if (previous == 6)
            previous = 8;
        tmp->previous09 = previous;
        actor->poseFlag = 0;
        func_0797A8(actor, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        func_0797A8(actor, 2, 0.125f, 0, 1, 0.0f);
        slot = tmp->slot;
        if (slot != 0xFFFF) {
            func_091FB0(&D_00216E78[tmp->resourceIndex], slot);
            tmp->slot = 0xFFFF;
        }
        actor->timer = 0.0f;
        actor->target = -1;
        actor->flags |= 0x40;
        actor->poseFlag = 0;
        break;
    case 13:
        actor->flags |= 0x400;
        data->targetX = actor->positionX + actor->axisX * 3.0f;
        data->targetZ = actor->positionZ + actor->axisZ * 3.0f;
        func_0797A8(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    }
    actor->state = state;
}

/* Pinned GNU EE links 652 bytes against 648 and first differs at +0x10
   in the prologue. Reopen when the actor data layout explains the
   rate reload and the case-local pose flag stores. */
