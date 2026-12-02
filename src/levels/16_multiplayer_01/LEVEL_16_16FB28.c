/* LEVEL_16:0x16FB28, 584 bytes. Applies a state transition and its pose changes. */
struct Slot {
    unsigned char pad00[0x18];
    unsigned char flags;
    unsigned char pad19[3];
};

struct SlotManager {
    struct Slot slots[12];
};

struct Owner {
    unsigned char pad00[0x58];
    struct SlotManager *manager;
};

struct ActorData {
    unsigned char pad00[0x30];
    struct Owner *owner;
    float scale;
};

struct ActorTemp {
    unsigned char pad00[0x68];
    unsigned char slot;
    unsigned char pad69[2];
    unsigned char poseLatch;
};

typedef struct Obj {
    unsigned char pad00[0x45];
    unsigned char state;
    unsigned char poseFlag;
    unsigned char pad47[0xD];
    struct ActorData *data;
    struct ActorTemp *temp;
    unsigned char pad5C[8];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
} Obj;

extern void func_06FCA8(Obj *actor, unsigned int index, float blend,
                        int first, int second, float rate);
extern float func_024960(void);
extern void func_14AAC8(struct Owner *owner, int slot);
extern void func_14AD70(struct Owner *owner, int slot);

void func_16FB28(void *actor_object, int state)
{
    Obj *actor = actor_object;
    struct ActorData *data = actor->data;
    struct ActorTemp *tmp = actor->temp;
    struct Owner *owner;
    int slot;

    if (actor->state == state)
        return;

    if (state != 5)
        tmp->poseLatch = 0;

    switch (state) {
    case 1:
        func_06FCA8(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 2:
        data->scale *= 1.5f;
        func_06FCA8(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 3:
        func_06FCA8(actor, 2, 0.125f, 0, 1, 0.0f);
        func_14AAC8(data->owner, tmp->slot);
        break;
    case 5:
        actor->poseFlag = 1;
        func_06FCA8(actor, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 6:
        func_06FCA8(actor, 0, 0.125f, 0, 1, 0.0f);
        actor->timer = func_024960();
        break;
    case 7:
        actor->flags |= 8;
        slot = tmp->slot;
        owner = data->owner;
        if (owner->manager->slots[slot].flags & 1)
            func_14AD70(owner, slot);
        func_06FCA8(actor, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
        actor->flags |= 0x40000;
        func_06FCA8(actor, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 10:
        actor->timer = 3.0f;
        func_06FCA8(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 11:
        func_06FCA8(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        func_06FCA8(actor, 16, 0.125f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}

/* The 584-byte body and 48-byte table reproduce at the reviewed USA
   placement under the pinned GNU EE and SN link. Review the table's
   packed relocations in the complete-module gate. */
