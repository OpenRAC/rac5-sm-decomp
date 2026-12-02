/* LEVEL_07:0x173170, 624 bytes. Changes an actor's state and updates its pose. */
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
    float vector[3];
    unsigned char pad40[6];
    unsigned char previous07;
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

extern struct Resource D_00244FF8[];
extern const float D_0022CB78[3];
extern void func_07EE90(Obj *actor, unsigned int index, float blend,
                        int first, int second, float rate);
extern void func_173A10(Obj *actor);
extern void func_0976E0(struct Resource *resource, unsigned int index);

void func_173170(Obj *actor, unsigned char state)
{
    struct StateData *data = actor->data;
    struct ActorTemp *tmp = actor->temp;
    unsigned short slot;
    unsigned char previous;

    if (actor->state == state)
        return;

    switch (state) {
    case 4:
        func_07EE90(actor, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 5:
        func_173A10(actor);
        func_07EE90(actor, 12, 0.125f, 0, 1, 0.0f);
        actor->poseFlag = 0;
        break;
    case 6:
        func_07EE90(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 7:
        actor->poseFlag = 0;
        func_07EE90(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
    case 9:
        data->field0C = 0;
        data->rate = 0.0f;
        data->field24 = 0;
        data->field20 = 0;
        data->field08 = 0;
        actor->poseFlag = 0;
        func_07EE90(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 10:
        data->rate = 0.0f;
        data->field24 = 0;
        data->field20 = 0;
        data->field08 = 0;
        data->field0C = 0;
        func_07EE90(actor, 5, 0.125f, 0, 1, data->rate);
        actor->poseFlag = 0;
        break;
    case 11:
        previous = actor->state;
        if (previous == 6)
            previous = 8;
        tmp->previous07 = previous;
        func_07EE90(actor, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        func_07EE90(actor, 2, 0.125f, 0, 1, 0.0f);
        slot = tmp->slot;
        if (slot != 0xFFFF) {
            func_0976E0(&D_00244FF8[tmp->resourceIndex], slot);
            tmp->slot = 0xFFFF;
        }
        actor->timer = 0.0f;
        actor->target = -1;
        actor->flags |= 0x40;
        break;
    case 13:
        actor->poseFlag = 0;
        tmp->vector[0] = D_0022CB78[0];
        tmp->vector[1] = D_0022CB78[1];
        tmp->vector[2] = D_0022CB78[2];
        func_07EE90(actor, 4, 0.125f, 0, 1, 0.0f);
        break;
    }
    actor->state = state;
}

/* Pinned GNU EE links 620 of 624 bytes and first differs at +0x10 in the
   prologue. Reopen when the actor data layout explains the reload of
   the freshly cleared rate in state 10. */
