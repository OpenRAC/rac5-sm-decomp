/* USA LEVEL_16.REL:0x116288, 680 bytes.
 * Update player-specific visibility weights and order the objects by camera distance.
 * gnu-ee-trial-divpad links 640 bytes with 146 differing words from +0x40.
 * Recover the loop lifetimes of the visibility counter and segment. The qsort import is displaced.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x10];
    Vec3 forward;
    char pad1C[0x14];
    Vec3 position;
    char pad3C[0xC0];
    int team;
} Object;

typedef struct {
    Vec3 start, end, delta;
} Segment;

typedef struct {
    char pad00[0x20];
    Object *object;
    float weight;
} Entry;

typedef struct {
    float distance_squared;
    unsigned int index;
} SortEntry;

extern Object *func_112CE8(unsigned int index);
extern void func_037D78(Object *object);
extern char *func_000DD0(void);
extern void func_0FAC78(Vec3 *start, Vec3 *end, Segment *segment);
extern int func_0F24E0(Segment *segment, int flags);
extern int func_116608(const void *a, const void *b);
extern void qsort(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *, const void *));

extern Object D_001CCC80;
extern Entry D_002DFA80[4];
extern SortEntry D_002DFB20[2][4];
extern unsigned int D_002DFB60[2];

void func_116288(void)
{
    unsigned int player;
    unsigned int i;
    unsigned int count;
    Object *self;
    Object *camera;
    Object *other;
    Entry *entry;
    SortEntry *sort;
    Segment segment;
    Vec3 from;
    Vec3 delta;
    float low;
    float high;
    float *selected;

    for (player = 0; player < 2; player++) {
        count = 0;
        self = func_112CE8(player);
        func_037D78(self);
        camera = func_000DD0() ? (Object *)func_000DD0() : &D_001CCC80;
        sort = &D_002DFB20[player][count];

        for (i = 0; i < 4; i++) {
            entry = &D_002DFA80[i];
            other = entry->object;
            if (other == 0 || other == self)
                continue;

            from.x = other->position.x + other->forward.x * 0.7f;
            from.y = other->position.y + other->forward.y * 0.7f;
            from.z = other->position.z + other->forward.z * 0.7f;
            func_0FAC78(&from, &camera->position, &segment);
            if (other->team == self->team || func_0F24E0(&segment, 0) < 0)
                entry->weight += 0.037037037f;
            else
                entry->weight -= 0.037037037f;

            low = 0.0f;
            high = 1.0f;
            if (entry->weight < low)
                selected = &low;
            else if (high < entry->weight)
                selected = &high;
            else
                selected = &entry->weight;
            entry->weight = *selected;
            count++;

            delta.x = camera->position.x - other->position.x;
            delta.y = camera->position.y - other->position.y;
            delta.z = camera->position.z - other->position.z;
            sort->index = i;
            sort->distance_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            sort++;
        }
        qsort(D_002DFB20[player], count, sizeof(*sort), func_116608);
        D_002DFB60[player] = count;
    }
}
