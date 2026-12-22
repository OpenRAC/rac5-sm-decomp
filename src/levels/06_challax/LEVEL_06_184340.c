/* RAC5 role
 * Symbol: func_184340
 * Name: MedicBot_HandleEvent
 * Kind: descriptive
 * Subsystem: Moby / MedicBot
 * Confidence: high
 * Behavior: Returns 1 when the object is already in state 15 or 16, except
 *   for event 7. Event 6 while the timer is positive activates the owner's
 *   slot, sets a slot flag and calls one of two helpers depending on the
 *   settings mode; event 7 deactivates the slot; event 10 removes the object
 *   and returns 3. Every handled call lowers the timer by the time step and
 *   marks the owner as active. When the timer runs out the slot is freed and
 *   the object is either removed (event 11) or unlinked and put in state 16,
 *   returning 3. After 3 seconds in the current phase an interruption stores
 *   the state to resume and enters state 15. Otherwise returns 2.
 * Evidence: The function lies between the activate and deactivate callbacks
 *   of MedicBot in the class callback table, and has the same event codes and
 *   return values as the accepted handlers LEVEL_06:0x16C198 and
 *   LEVEL_06:0x1ACAE0. func_076268 removes the object. The exact meaning of
 *   the slot flag 8 is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x184340; one complete USA placement
 */

/* LEVEL_06.REL:0x184340 */
typedef struct Link Link;
typedef struct Actor Actor;

struct Link {
    Link *next;
    unsigned char reserved_04[0x10];
    Link *previous;
};

typedef struct {
    unsigned char reserved_00[0x18];
    unsigned char flags;
    unsigned char reserved_19[3];
} Slot;

typedef struct {
    unsigned char reserved_00[0x15A];
    unsigned char activity;
} OwnerWork;

typedef union {
    Slot *slots;
    OwnerWork *work;
} OwnerData;

typedef struct {
    unsigned char reserved_00[0x58];
    OwnerData data;
} Owner;

typedef struct {
    unsigned char reserved_00[0x2C];
    Owner *owner;
    unsigned char reserved_30[0x14];
    int mode;
} Settings;

typedef struct {
    Link link;
    unsigned char reserved_18[0x78];
    float timer;
    unsigned char reserved_94[0x38];
    float elapsed;
    unsigned char reserved_D0[4];
    unsigned char previous_state;
    unsigned char resume_state;
    unsigned char slot;
    unsigned char reserved_D7[3];
    unsigned char phase;
} Work;

struct Actor {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[0xE];
    Settings *settings;
    Work *work;
    unsigned char reserved_5C[8];
    int flags;
};

extern void func_015A18(Actor *actor, int active, Owner *owner, int slot);
extern void func_076268(Actor *actor, int a1);
extern void func_1860B0(Actor *actor, int state);
extern void func_187528(char *object);
extern void func_187690(Actor *actor);

static __inline__ void Unlink(Link *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

int func_184340(Actor *actor, int event, int interrupted, float delta)
{
    Settings *settings;
    Work *work;
    Slot *slot;

    settings = actor->settings;
    work = actor->work;
    if ((unsigned int)(actor->state - 15) < 2u && event != 7) {
        return 1;
    }
    if (event == 6 && work->timer > 0.0f) {
        func_015A18(actor, 1, settings->owner, work->slot);
        if (settings->owner != 0) {
            slot = settings->owner->data.slots;
            slot += work->slot;
            slot->flags |= 8;
        } else {
            actor->flags |= 0x10;
        }
        if (settings->mode != 0) {
            actor->flags &= ~0x800;
            work->phase = 2;
            func_187690(actor);
        } else {
            actor->flags |= 0x800;
            func_187528((char *)actor);
        }
    } else if (event != 7) {
        if (event == 10) {
        remove:
            func_076268(actor, 1);
            return 3;
        }
    } else {
        func_015A18(actor, 0, settings->owner, work->slot);
    }
    work->timer -= delta;
    settings->owner->data.work->activity = 1;
    if (work->timer < 0.0f) {
        func_015A18(actor, 0, settings->owner, work->slot);
        if (event == 11) {
            goto remove;
        }
        Unlink(&actor->work->link);
        work->phase = 0;
        func_1860B0(actor, 16);
        return 3;
    }
    if (work->elapsed >= 3.0f && interrupted != 0) {
        if (actor->state == 9) {
            work->resume_state = 10;
        } else if (actor->state == 6) {
            if (settings->mode != 0) {
                work->resume_state = 6;
            } else {
                work->resume_state = work->previous_state;
            }
        } else {
            work->resume_state = actor->state;
        }
        func_1860B0(actor, 15);
        work->elapsed = 0.0f;
    }
    return 2;
}
