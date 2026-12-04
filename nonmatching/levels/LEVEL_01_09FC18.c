/*
 * USA LEVEL_01.REL candidate [0x09FC18, 0x09FDA8).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 412 / 400 bytes.
 * First differing word at +0x4.
 * Recover the shared block layout, then measure the existing division route
 * with the original arena and callbacks.
 */
typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;

struct State;

struct Block {
    struct Block *owned_next;
    Node available;
    unsigned int buffer_offset;
    int used;
    int capacity;
    struct State *owner;
};

struct Allocation {
    unsigned char *base;
    int stride;
    void (*initialize)(struct State *, struct Block *);
    void *(*take)(struct State *, struct Block *, int);
};

struct State {
    Node registered;
    struct Block *blocks;
    Node available;
    struct Allocation *allocation;
    int count;
};

struct Pool {
    unsigned int word0;
    struct Block *free_blocks;
    unsigned int word8;
    unsigned int word12;
    unsigned char *limit;
};

extern struct Pool D_0029C650;
extern void func_09F870(Node *);

void *func_09FC18(int *written, struct State *state, int count)
{
    Node *head = &state->available;
    Node *last;
    struct Allocation *allocation;
    struct Block *block;
    int used;
    int remaining;
    void *result;

    if (!state->registered.prev)
        func_09F870(&state->registered);
    last = head->next;
    allocation = state->allocation;
    if (last == head) {
        block = D_0029C650.free_blocks;
        if (!block) {
            *written = 0;
            return 0;
        }
        D_0029C650.free_blocks = block->owned_next;
        block->owned_next = state->blocks;
        state->blocks = block;
        block->owner = state;
        block->used = 0;
        block->capacity = ((int)D_0029C650.limit - (int)allocation->base) /
                          allocation->stride;
        if (allocation->initialize)
            allocation->initialize(state, block);
        block->available.prev = head;
        block->available.next = head->next;
        head->next->prev = &block->available;
        head->next = &block->available;
    } else {
        block = (struct Block *)((char *)last - 4);
    }

    used = block->used;
    remaining = block->capacity - used;
    if (remaining < count)
        count = remaining;
    if (allocation->take) {
        result = allocation->take(state, block, count);
        count = block->used - used;
    } else {
        block->used = used + count;
        result = allocation->base + block->buffer_offset + allocation->stride * used;
    }
    if (block->used == block->capacity) {
        block->available.next->prev = block->available.prev;
        block->available.prev->next = block->available.next;
    }
    state->count += count;
    *written = count;
    return result;
}
