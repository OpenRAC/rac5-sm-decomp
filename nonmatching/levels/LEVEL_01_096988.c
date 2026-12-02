/*
 * USA LEVEL_01.REL candidate [0x096988, 0x096B20).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 428 / 408 bytes.
 * First differing word at +0x0.
 * Recover pool and texture-output types and measure the qualified division
 * form after confirming the texture dimensions contract.
 */
struct Request {
    unsigned int code;
    unsigned int generator;
    unsigned short stride;
    unsigned char flags;
    unsigned char mode;
    unsigned int setup;
};

struct Link {
    struct Link *next;
    struct Link *prev;
};

struct Entry {
    struct Request request;
    struct Link active;
    struct Link free;
    unsigned short index;
    unsigned char state;
    unsigned char capacity_mask;
    unsigned short width;
    unsigned short height;
};

struct Table {
    unsigned char header[0x3C];
    struct Entry entries[256];
    int count;
    unsigned char between_count_and_queue[0x200];
    unsigned short queue[256];
    int queue_count;
    unsigned char reserved[5];
    unsigned char dirty;
};

extern struct Table D_00298290;
extern void func_099350(int *, int *, int);

int func_096988(int *key, int allow_reuse)
{
    const struct Request *request = (const struct Request *)key;
    struct Entry *entry;
    int width, height;
    int index = D_00298290.count;
    int capacity = 0x1000 / request->stride;

    entry = D_00298290.entries + index;
    if (index >= 256) {
        if (!allow_reuse)
            return -1;
        do {
            if (entry == D_00298290.entries)
                return -1;
            --entry;
        } while (!(entry->request.flags & 1) ||
                 entry->free.prev != &entry->active ||
                 entry->free.prev->prev != &entry->active);
        index = entry - D_00298290.entries;
    } else {
        D_00298290.count = index + 1;
    }

    func_099350(&width, &height, (request->code >> 16) & 0x7ff);
    entry->request = *request;
    entry->width = width;
    entry->height = height;
    entry->capacity_mask = capacity - 1;
    entry->active.next = &entry->active;
    entry->free.next = &entry->active;
    entry->free.prev = &entry->active;
    entry->index = index;
    entry->state = 0;
    entry->active.prev = &entry->active;
    D_00298290.dirty = 1;
    if (request->setup != 0) {
        D_00298290.queue[D_00298290.queue_count] = index;
        ++D_00298290.queue_count;
    }
    return index;
}
