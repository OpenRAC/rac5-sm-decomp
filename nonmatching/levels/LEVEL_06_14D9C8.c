/*
 * LEVEL_06.REL [0x14D9C8, 0x14DBD8).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 528 of 528 bytes with 106 differing words. First
 * difference +0x8.
 * Reopen on the parameter copy and removal-path scheduling. Both placements need role-
 * based local binding.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct QueueNode {
    struct QueueNode *next;
    unsigned char reserved_04[0x10];
    struct QueueNode *previous;
    float elapsed;
} QueueNode;

typedef struct {
    unsigned char reserved_00[0x2C];
    void *owner;
    unsigned char reserved_30[0xE];
    unsigned char slot;
    unsigned char reserved_3F;
    Vec4 direction;
    unsigned char reserved_50[0xC];
    float time;
} Settings;

typedef struct Actor {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[0xE];
    Settings *settings;
    QueueNode *node;
    unsigned char reserved_5C[8];
    unsigned int flags;
} Actor;

extern float D_0020CA50[];
extern float D_0020CA60[];

extern void func_015A18(Actor *, int, void *, unsigned char);
extern void func_076268(Actor *, int);
extern void func_1BA0A0(Vec4 *, Actor *, Vec4 *, Vec4 *, Actor *, float, float);
extern void func_14DBD8(Actor *, unsigned char);

int func_14D9C8(Actor *actor, int event, int index, Vec4 *position,
                Vec4 *direction, Actor *other, float elapsed)
{
    Settings *settings = actor->settings;
    QueueNode *node = actor->node;

    if (actor->state == 8 && event != 7)
        return 1;

    if (event == 10)
        goto remove;
    if (event == 6 && 0.0f < settings->time)
        func_015A18(actor, 1, settings->owner, settings->slot);
    else if (event == 7)
        func_015A18(actor, 0, settings->owner, settings->slot);

    settings->time -= elapsed;
    if (settings->time <= 0.0f) {
        if (event == 11)
            goto remove;

        func_015A18(actor, 0, settings->owner, settings->slot);
        actor->flags |= 8;
        func_1BA0A0(&settings->direction, actor, position, direction, other,
                    D_0020CA50[index], D_0020CA60[index]);

        if (node->previous != 0) {
            node->previous->next = node->next;
            if (node->next != 0)
                node->next->previous = node->previous;
            node->previous = 0;
        }
        func_14DBD8(actor, 8);
        return 3;
    }

    if (actor->state != 9 && node->elapsed >= 1.5f) {
        node->elapsed = 0.0f;
        func_14DBD8(actor, 9);
    }
    return 2;

remove:
    func_076268(actor, 1);
    return 3;
}
