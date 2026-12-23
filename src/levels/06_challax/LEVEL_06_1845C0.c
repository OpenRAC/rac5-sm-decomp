/* RAC5 role
 * Symbol: func_1845C0
 * Name: MedicBot_Deactivate
 * Kind: descriptive
 * Subsystem: Moby / MedicBot
 * Confidence: high
 * Behavior: Shuts a medic bot down. It clears the bot's slot in its owner's
 *   slot array, lowering the owner's use count when the slot was active,
 *   unlinks the bot from its list, releases its four particle effects, clears
 *   the bot's bit in the active set with func_017DD8 and removes its child
 *   object. When an object is held, it clears that object's flag 0x400, calls
 *   the release function of the bot's kind from D_002122F8 and forgets the
 *   object.
 * Evidence: The class callback table names this slot MedicBot::deactivate.
 *   func_090550 is the module's particle destroy routine and func_076268
 *   removes an object. The entries of D_002122F8 are 16 bytes with the called
 *   function at offset 4; the meaning of the other words is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1845C0; one complete USA placement
 */

/* LEVEL_06.REL:0x1845C0 */
typedef struct Link {
    struct Link *next;
    char pad04[0x10];
    struct Link *previous;
} Link;

typedef struct {
    char pad00[0x18];
    unsigned char active : 1;
    unsigned char other : 7;
    char pad19[3];
} Slot;

typedef struct {
    char pad00[0x158];
    unsigned char used;
} OwnerWork;

typedef union {
    Slot *slots;
    OwnerWork *work;
} OwnerData;

typedef struct {
    char pad00[0x58];
    OwnerData data;
} Owner;

typedef struct {
    char pad00[0x64];
    int flags;
} Held;

typedef struct {
    char pad00[0x2C];
    Owner *owner;
    char pad30[0x14];
    Held *held;
} Settings;

typedef struct {
    Link link;
    char pad18[0x7C];
    int *effects[4];
    char padA4[8];
    char *child;
    char padB0[0x26];
    unsigned char slot;
    char padD7[2];
    signed char kind;
} Work;

typedef struct {
    char pad00[0x54];
    Settings *settings;
    Work *work;
} Actor;

typedef struct {
    int pad00;
    void (*release)(Held *held);
    int pad08[2];
} HoldType;

struct ActiveParticle {
    int *record;
};

extern struct ActiveParticle D_001E5298;
extern HoldType D_002122F8[];
extern void *memset(void *out, int value, unsigned int size);
extern void func_017DD8(Actor *actor);
extern void func_076268(char *object, int notify);
extern void func_090550(int *address);

static __inline__ void FreeSlot(Owner *owner, int index)
{
    Slot *slot = &owner->data.slots[index];

    if (slot->active)
        owner->data.work->used--;
    memset(slot, 0, sizeof(Slot));
}

static __inline__ void Unlink(Link *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

#define RELEASE(slot) \
    do { \
        if (slot) { \
            if (slot == D_001E5298.record) \
                D_001E5298.record = 0; \
            else \
                func_090550(slot); \
        } \
        slot = 0; \
    } while (0)

void func_1845C0(Actor *actor)
{
    Settings *settings = actor->settings;
    Work *work = actor->work;

    if (settings->owner != 0)
        FreeSlot(settings->owner, work->slot);
    Unlink(&work->link);
    RELEASE(work->effects[0]);
    RELEASE(work->effects[1]);
    RELEASE(work->effects[2]);
    RELEASE(work->effects[3]);
    func_017DD8(actor);
    if (work->child != 0)
        func_076268(work->child, 1);
    if (settings->held != 0) {
        HoldType *type;

        settings->held->flags &= ~0x400;
        type = &D_002122F8[work->kind];
        type->release(settings->held);
        settings->held = 0;
    }
}
