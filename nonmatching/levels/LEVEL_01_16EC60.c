/* USA LEVEL_01.REL:0x16EC60, measured with gnu-ee-trial-divpad.
 * 564 of 568 bytes, 80 differing words, first at +0x0C.
 * Recover pair-array setup and qualify the address-taken comparator binding.
 */
typedef struct Subject {
    char reserved[0x30];
    float position[3];
} Subject;

typedef struct Entry {
    Subject *subject;
    char pad_04[0x14];
    unsigned char flags;
    char pad_19[3];
} Entry;

typedef struct Group {
    Entry entries[12];
    char pad_150[8];
    unsigned char count;
} Group;

typedef struct Selector {
    char reserved[0x15];
    unsigned char quota;
} Selector;

typedef struct Distance {
    float distance;
    int index;
} Distance;

extern float sqrtf(float);
extern void qsort(void *, unsigned int, unsigned int,
                  int (*)(const void *, const void *));
extern int func_16EE98(const void *, const void *);
extern void func_16E110(Group *, Selector *, const float *);

void func_16EC60(void *group, void *selector, void *position)
{
    Group *g = group;
    Selector *s = selector;
    const float *point = position;
    Distance distances[12];
    unsigned int count = 0;
    unsigned int quota = s->quota;
    unsigned int i;
    Entry *entry = g->entries;

    for (i = 0; i < 12; ++i, ++entry) {
        if (entry->flags & 1) {
            const float *p = entry->subject->position;
            float x, y, z;

            distances[count].index = i;
            x = p[0] - point[0];
            y = p[1] - point[1];
            z = p[2] - point[2];
            distances[count].distance = sqrtf(x * x + y * y + z * z);
            if (entry->flags & 2)
                distances[count].distance -= 1.0f;
            ++count;
        }
    }

    if (quota < g->count) {
        qsort(distances, count, sizeof(distances[0]), func_16EE98);
        for (i = 0; i < quota; ++i)
            g->entries[distances[i].index].flags |= 2;
        for (i = quota; i < g->count; ++i)
            g->entries[distances[i].index].flags &= ~2;
    } else {
        int j;

        for (j = 0; j < g->count; ++j)
            g->entries[distances[j].index].flags |= 2;
    }
    func_16E110(g, s, point);
}
