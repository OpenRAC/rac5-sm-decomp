/*
 * LEVEL_06.REL [0x198CC8, 0x198E70).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 432 of 424 bytes with 84 differing words. First difference
 * +0x8.
 * Reopen on common teardown-branch flow and per-module local bindings for the same
 * SentryTurret01 event callback.
 */
typedef struct {
    unsigned char reserved_00[0x58];
    void *slots;
} SlotOwner;

typedef struct {
    SlotOwner *slot_owner;
} Links;

typedef struct {
    unsigned short sound_index;
    unsigned char reserved_02;
    unsigned char pool_index;
    unsigned char reserved_04[0x10];
    unsigned char slot;
    unsigned char reserved_15;
    unsigned char inhibit_timer;
    unsigned char reserved_17[0x19];
    char *sound;
    unsigned char reserved_34[5];
    unsigned char sound_active;
} Work;

typedef struct {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[0xE];
    Links *links;
    Work *work;
    unsigned char reserved_5C[0x14];
    float timer;
} Actor;

typedef struct {
    unsigned char storage[0x68];
} Pool;

extern Pool D_0021C478[];
extern void func_015A18(Actor *, int, SlotOwner *, unsigned char);
extern void func_072FC8(void *, unsigned int, int, int);
extern void func_076268(void *, int);
extern void func_08E4A8(Pool *, unsigned int);
extern void func_07A718(char *);

int func_198CC8(Actor *actor, int event, float delta)
{
    Links *links = actor->links;
    Work *work = actor->work;

    if (event == 6 && 0.0f < actor->timer) {
        func_015A18(actor, 1, links->slot_owner, work->slot);
    } else if (event == 7) {
        func_015A18(actor, 0, links->slot_owner, work->slot);
    } else if (event == 10) {
        goto teardown;
    }

    if (actor->state < 2 || work->inhibit_timer != 0)
        return 1;

    actor->timer -= delta;
    func_072FC8(actor, 0xFF0000FFu, 1, 0);
    if (actor->timer <= 0.0f) {
        func_015A18(actor, 0, links->slot_owner, work->slot);
        if (event == 11)
            goto teardown;
        work = actor->work;
        if (work->sound_active != 0) {
            Pool *pool = &D_0021C478[work->pool_index];
            if (work->sound_index != 0xFFFF)
                func_08E4A8(pool, work->sound_index);
            work->sound_index = 0xFFFF;
            work->sound_active = 0;
        }
        if (work->sound != 0) {
            func_07A718(work->sound);
            work->sound = 0;
        }
        actor->state = 7;
        return 3;
    }
    return 2;

teardown:
    func_076268(actor, 1);
    return 3;
}
