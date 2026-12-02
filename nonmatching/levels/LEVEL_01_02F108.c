/* USA LEVEL_01.REL:0x02F108, 576-byte body.
 * gnu-ee-trial-divpad / gnu-ee-trial links 604 bytes.
 * 81 differing words, first at +0xE8.
 * Reopen by recovering the two inlined insert paths and the exact ring scan
 * exit. The retained source preserves the conditional updates and second
 * dispatch.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char flags;
    unsigned char pad01;
    unsigned short id;
    Vec3 velocity;
    char pad10[0x14];
    float life;
    char pad28[0x0c];
    float delay;
} MovingEntry;

typedef struct {
    unsigned short *ids;
    char pad04[4];
    unsigned int mask;
    int capacity;
    int head;
    int count;
    char pad18[0x0c];
    int scan_limit;
} IdQueue;

extern void func_02EB50(MovingEntry *entry, Vec3 *position, const float *accel);
extern void func_02ED98(MovingEntry *entry, Vec3 *position, void *context,
                        const float *accel, float first, float second);

static __inline__ unsigned char AppendId(IdQueue *queue, unsigned short id)
{
    int count = queue->count;

    if (count == queue->capacity)
        return 0;
    queue->ids[(queue->head + count) & queue->mask] = id;
    queue->count = count + 1;
    return 1;
}

void func_02F108(MovingEntry *entry, IdQueue *queue, Vec3 *position, void *context,
                 const float *accel, float first, float second)
{
    entry->life -= 1.0f;
    position->x += entry->velocity.x;
    position->y = (position->y + entry->velocity.y) + 0.5f * *accel;
    position->z += entry->velocity.z;
    entry->velocity.y += *accel;

    if ((entry->flags & 0x15) == 0x10) {
        entry->delay -= 1.0f;
        func_02EB50(entry, position, accel);
    }
    if ((entry->flags & 0x19) == 0) {
        if (AppendId(queue, entry->id))
            entry->flags |= 8;
    }
    if ((entry->flags & 0x19) == 8) {
        int count = queue->count;
        int limit = count < queue->scan_limit ? count : queue->scan_limit;
        int head = queue->head;
        int i = head;
        int end = head + limit;
        unsigned int mask = queue->mask;
        unsigned short *ids = queue->ids;
        int found = 0;

        while (i != end) {
            if (ids[i & mask] == entry->id) {
                found = 1;
                break;
            }
            i++;
        }
        if (!found && count < queue->scan_limit)
            found = AppendId(queue, entry->id);
        if (found)
            func_02ED98(entry, position, context, accel, first, second);
    }
}
