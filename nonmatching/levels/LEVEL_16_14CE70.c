/* The active entries are ranked by distance, with a one-unit preference for
   entries selected on the preceding update. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} SceneObject;

typedef struct {
    SceneObject *object;
    char pad04[0x14];
    unsigned char flags;
    char pad19[3];
} SceneEntry;

typedef struct {
    SceneEntry entries[12];
    SceneObject *(*owner_of[12])(SceneObject *);
} SceneGroup;

typedef struct {
    char pad00[0x15];
    unsigned char limit;
} SceneSettings;

typedef struct {
    float distance;
    unsigned int entry;
} DistanceEntry;

extern float sqrtf(float value);
extern void qsort(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *, const void *));
extern int func_14D0C0(const void *, const void *);
extern void func_14C320(SceneGroup *, SceneSettings *, SceneObject *, Vec3 *);

void func_14CE70(SceneGroup *group, SceneSettings *settings,
                 SceneObject *owner, Vec3 *position)
{
    DistanceEntry ranked[12];
    unsigned int count = 0;
    unsigned int i;
    unsigned int limit = settings->limit;

    for (i = 0; i < 12; i++) {
        SceneEntry *entry = &group->entries[i];
        float dx, dy, dz;
        float distance;

        if (!(entry->flags & 1) || group->owner_of[i](entry->object) != owner)
            continue;

        ranked[count].entry = i;
        dx = entry->object->position.x - position->x;
        dy = entry->object->position.y - position->y;
        dz = entry->object->position.z - position->z;
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        if (entry->flags & 2)
            distance -= 1.0f;
        ranked[count].distance = distance;
        count++;
    }

    if (count > limit) {
        qsort(ranked, count, sizeof(ranked[0]), func_14D0C0);
        for (i = 0; i < limit; i++)
            group->entries[ranked[i].entry].flags |= 2;
        for (; i < count; i++)
            group->entries[ranked[i].entry].flags &= ~2;
    } else {
        for (i = 0; i < count; i++)
            group->entries[ranked[i].entry].flags |= 2;
    }

    func_14C320(group, settings, owner, position);
}

/* USA LEVEL_16 links 584 of 588 bytes with gnu-ee-trial-divpad.
   120 differing words, first at +0x8.
   Recover the indexed walk and float-bias lifetime, then compare the named
   sqrtf/qsort offsets and establish local callback/helper bindings. */
