/* LEVEL_06:0x14DBD8, 552 bytes. Changes the actor's state and pose. */
struct Entry {
    unsigned char pad00[0x18];
    unsigned char flags;
    unsigned char pad19[3];
};

struct Owner {
    unsigned char pad00[0x58];
    struct Entry *entries;
};

struct ActorData {
    unsigned char pad00[0x2C];
    struct Owner *owner;
    unsigned char pad30[0xE];
    unsigned char entryIndex;
    unsigned char choice;
};

struct Pose {
    unsigned char pad00[8];
    float blend;
};

typedef struct Obj {
    unsigned char pad00[0x45];
    unsigned char state;
    unsigned char poseFlag;
    unsigned char pad47;
    struct Pose *pose;
    unsigned char pad4C[8];
    struct ActorData *data;
    unsigned char pad58[0x18];
    float timer;
} Obj;

extern void func_076908(Obj *actor, unsigned int index, float blend,
                        int first, int second, float rate);
extern void func_14DE00(Obj *actor);
extern void func_15BA68(struct Owner *owner, int index);
extern void func_15BBE0(struct Owner *owner, int index);
extern int rand(void);

void func_14DBD8(Obj *actor, unsigned char state)
{
    struct ActorData *data = actor->data;
    int index;
    struct Owner *owner;

    if (actor->state == state)
        return;

    index = data->entryIndex;
    owner = data->owner;
    if (owner->entries[index].flags & 1)
        func_15BBE0(owner, index);

    switch (state) {
    case 3:
        func_076908(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 4:
        func_076908(actor, 5, 0.125f, 0, 1, 0.0f);
        func_14DE00(actor);
        actor->poseFlag = 0;
        break;
    case 5:
        func_076908(actor, 1, 0.125f, 0, 1, 0.0f);
        actor->pose->blend = ((float)rand() * (1.0f / 2147483648.0f)) * 0.25f + 0.75f;
        break;
    case 6:
        func_076908(actor, 4, 0.125f, 0, 1, 0.0f);
        actor->poseFlag = 0;
        func_15BA68(data->owner, data->entryIndex);
        break;
    case 7:
        func_076908(actor, 3, 0.125f, 0, 1, 0.0f);
        actor->timer = 0.0f;
        actor->poseFlag = 0;
        data->choice = rand() % 2;
        func_14DE00(actor);
        break;
    case 8:
        func_076908(actor, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        func_076908(actor, 6, 0.125f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}

/* Pinned GNU EE links 552 bytes with a first difference at +0x00 in the
   stack frame. Reopen when the signed remainder used in state 7 can be
   reproduced with the original division and live ranges. */
