/* RAC5 role
 * Symbol: func_20FC98
 * Name: AssignChunksToNodes
 * Kind: descriptive
 * Subsystem: Lightweight animation / Pool
 * Confidence: medium
 * Behavior: Walks a linked list of nodes and gives each one as many 144-byte
 *   blocks as its count asks for, in order, until the list ends or the pool in
 *   D_00282388 has no room. For each served node it fills one 12-byte entry
 *   with the node and the start of its blocks, and stores the entry in the
 *   node. It then moves the pool position past the used blocks, writes the
 *   number of entries through the first parameter and returns the first entry.
 * Evidence: Another function of the same animation code allocates the entry
 *   array D_003EB474 with 12 bytes per entry. The position and end of the pool
 *   are at +0x1A9C and +0x1AA0 and are handled in units of 144 bytes. The
 *   caller passes a list from its own object. What the blocks hold is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x20FC98; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x20FC98 */
struct Chunk {
    char data[144];
};

struct Pool {
    char pad_0000[0x1A9C];
    struct Chunk *cur;
    struct Chunk *end;
};

struct Node;

struct Entry {
    struct Node *node;
    struct Chunk *first;
    struct Chunk *next;
};

struct Node {
    char pad_000[0x114];
    unsigned int count;
    struct Node *next;
    struct Entry *entry;
};

extern struct Pool D_00282388;
extern struct Entry *D_003EB474;

static __inline__ void Advance(struct Pool *pool, int count)
{
    pool->cur += count;
}

struct Entry *func_20FC98(int *count_out, struct Node **list)
{
    struct Chunk *cur = D_00282388.cur;
    struct Chunk *limit = cur + (D_00282388.end - cur);
    struct Entry *base = D_003EB474;
    struct Entry *entry = base;
    struct Node *node = *list;
    int used;
    int count;

    while (node != 0) {
        unsigned int blocks = node->count;

        if (cur + blocks > limit)
            break;
        node->entry = entry;
        entry->first = cur;
        entry->next = cur;
        entry->node = node;
        cur += blocks;
        node = node->next;
        entry++;
    }
    used = cur - D_00282388.cur;
    count = entry - base;
    Advance(&D_00282388, used);
    *count_out = count;
    return base;
}
