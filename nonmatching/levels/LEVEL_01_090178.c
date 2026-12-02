/* USA LEVEL_01.REL [0x090178, 0x090568).
 * pinned/gnu-ee-trial. Linked body 560 B, retail body 1008 B.
 * 252 differing words, first difference +0x0.
 * -quiet -O2 -G0. 20 reviewed placements.
 * Establish the original source representation of the repeated packed-field writes and
 * qualify a callee-save route against the queue and caller controls.
 */
struct Surface;

typedef struct QueueEntry QueueEntry;
struct QueueEntry {
    union {
        unsigned int word;
        struct {
            unsigned char first;
            unsigned char second;
            unsigned char sequence;
        } bytes;
    } header;
    unsigned int sort_key;
    float scale;
    unsigned int value_0c;
    unsigned int value_10;
    const void *packet;
    unsigned int packet_size;
    unsigned int value_1c;
    const struct Surface *surface;
    QueueEntry *next;
};

extern QueueEntry D_0028AD90[0x400];
extern unsigned short D_00294D94;
extern unsigned short D_00294D98[4];
extern unsigned short D_00294DA0[4];
extern QueueEntry *D_00294DA8[4][0x300];

extern void func_090118(QueueEntry **, QueueEntry *);

void func_090178(unsigned short item, unsigned short bucket, unsigned short mode,
                 unsigned int value_0c, unsigned int flag_24, unsigned int view,
                 unsigned int flag_25, unsigned int phase, float scale,
                 const void *packet, unsigned int packet_size, unsigned char first,
                 unsigned char second, const struct Surface *surface,
                 unsigned int value_10, unsigned int value_1c, unsigned short order)
{
    QueueEntry *entry;
    unsigned short minimum;
    unsigned short maximum;

    if (D_00294D94 >= 0x400 || bucket >= 0x300)
        return;

    minimum = D_00294D98[view];
    D_00294D98[view] = bucket < minimum ? bucket : minimum;
    maximum = D_00294DA0[view];
    if (maximum < bucket)
        maximum = bucket;

    entry = &D_0028AD90[D_00294D94];
    entry->header.bytes.sequence = D_00294D94;
    entry->sort_key = (entry->sort_key & 0x3fffffffu) | (view << 30);
    entry->sort_key = (entry->sort_key & 0xc00fffffu) | ((bucket & 0x3ffu) << 20);
    entry->header.word = (entry->header.word & 0xe3ffffffu) | ((mode & 7u) << 26);
    entry->sort_key = (entry->sort_key & 0xfff001ffu) | ((order & 0x7ffu) << 9);
    entry->sort_key = (entry->sort_key & 0xfffffe00u) | (item & 0x1ffu);
    D_00294DA0[view] = maximum;
    entry->header.word = (entry->header.word & 0xfeffffffu) | ((flag_24 & 1u) << 24);
    entry->header.word = (entry->header.word & 0xfdffffffu) | ((flag_25 & 1u) << 25);
    entry->scale = scale;
    entry->header.bytes.first = first;
    entry->header.bytes.second = second;
    entry->value_0c = value_0c;
    entry->header.word = (entry->header.word & 0x9fffffffu) | ((phase & 3u) << 29);
    entry->surface = surface;
    entry->value_10 = value_10;
    entry->packet = packet;
    entry->packet_size = packet_size;
    entry->value_1c = value_1c;
    entry->next = 0;

    func_090118(&D_00294DA8[view][bucket], entry);
    D_00294D94++;
}
