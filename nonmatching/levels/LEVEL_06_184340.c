/*
 * LEVEL_06.REL [0x184340, 0x1845BC).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 636 of 636 bytes with 109 differing words. First
 * difference +0x4.
 * Reopen on keeping the event inputs live across notifications and on state dispatch
 * scheduling.
 */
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
    unsigned int flags;
};

extern void func_015A18(Actor *, int, Owner *, unsigned char);
extern void func_076268(Actor *, int);
extern void func_1860B0(void *, int);
extern void func_187528(char *);
extern void func_187690(Actor *);

int func_184340(Actor *actor, int event, int interrupted, float delta)
{
    Settings *settings = actor->settings;
    Work *work = actor->work;

    if ((unsigned int)(actor->state - 15) < 2u && event != 7)
        return 1;

    if (event == 6) {
        if (work->timer > 0.0f) {
            func_015A18(actor, 1, settings->owner, work->slot);
            if (settings->owner != 0)
                settings->owner->data.slots[work->slot].flags |= 8;
            else
                actor->flags |= 0x10;

            if (settings->mode != 0) {
                actor->flags &= ~0x800u;
                work->phase = 2;
                func_187690(actor);
            } else {
                actor->flags |= 0x800;
                func_187528((char *)actor);
            }
        }
    } else if (event == 7) {
        func_015A18(actor, 0, settings->owner, work->slot);
    } else if (event == 10) {
        goto remove;
    }

    work->timer -= delta;
    settings->owner->data.work->activity = 1;
    if (work->timer < 0.0f) {
        Link *link;

        func_015A18(actor, 0, settings->owner, work->slot);
        if (event == 11)
            goto remove;
        link = &actor->work->link;
        if (link->previous != 0) {
            link->previous->next = link->next;
            if (link->next != 0)
                link->next->previous = link->previous;
            link->previous = 0;
        }
        work->phase = 0;
        func_1860B0(actor, 16);
        return 3;
    }
    if (work->elapsed >= 3.0f && interrupted != 0) {
        unsigned char state = actor->state;

        if (state == 9)
            work->resume_state = 10;
        else if (state == 6 && settings->mode == 0)
            work->resume_state = work->previous_state;
        else
            work->resume_state = state;
        func_1860B0(actor, 15);
        work->elapsed = 0.0f;
    }
    return 2;

remove:
    func_076268(actor, 1);
    return 3;
}
