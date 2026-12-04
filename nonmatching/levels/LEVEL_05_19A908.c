/*
 * LEVEL_05.REL [0x19A908, 0x19AABC).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 404 of 436 bytes with 86 differing words. First difference
 * +0x8.
 * Reopen on how event 10 and event 11 share the linking and removal blocks.
 */
typedef struct Actor Actor;

typedef struct {
    unsigned char reserved_00[8];
    Actor *linked;
} Settings;

typedef struct {
    unsigned char reserved_00[0x1C];
    float timer;
    unsigned char reserved_20[4];
    float wait;
    unsigned char reserved_28[0x10];
    unsigned char slot;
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

typedef struct State State;

extern void func_016758(Actor *, int, State *, unsigned char);
extern void func_079CF8(Actor *, int);
extern void func_07FE28(Actor *);
extern void func_162870(Actor *, int);
extern void func_19AB60(Actor *, int);

int func_19A908(Actor *actor, int event, float elapsed)
{
    Work *work;

    if (actor->state == 9 && event != 7)
        return 0;

    work = actor->work;
    if (event == 6) {
        if (work->timer > 0.0f)
            func_016758(actor, 1, 0, 0);
    } else if (event == 7) {
        func_016758(actor, 0, 0, 0);
    } else if (event == 10) {
        goto remove;
    }

    work->timer -= elapsed;
    if (work->timer <= 0.0f) {
        func_016758(actor, 0, 0, 0);
        if (event == 11)
            goto remove;
        actor->flags |= 8;
        func_19AB60(actor, 9);
        return 3;
    }

    if (!(work->wait > 0.0f) && actor->state != 8) {
        work->wait = 3.0f;
        func_19AB60(actor, 8);
    }
    return 2;

remove:
    if (actor->settings->linked != 0) {
        actor->flags |= 0x400;
        func_162870(actor->settings->linked, work->slot);
        func_07FE28(actor);
    } else {
        func_079CF8(actor, 1);
    }
    return 3;
}
