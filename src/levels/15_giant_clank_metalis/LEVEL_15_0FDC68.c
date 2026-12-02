/* Attaches the ring entry to its target and initializes its two positions. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    int word0C;
    int word10;
    int word14;
} Motion;

typedef struct {
    char *target;
    Motion motion;
    Vec3 previous;
} Entry;

extern Vec3 D_0016C5D8;

void func_0FDC68(char *handle, char *target)
{
    Entry *entry = (Entry *)handle;
    Motion *motion = &entry->motion;

    entry->target = target;
    entry->previous = D_0016C5D8;
    motion->position = entry->previous;
    motion->word14 = 0;
    motion->word10 = 0;
    motion->word0C = 0;
}
