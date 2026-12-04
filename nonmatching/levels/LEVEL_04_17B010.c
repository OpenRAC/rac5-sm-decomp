/* USA LEVEL_04:0x17B010. Spawns using an object and signed selector. The pinned GNU EE profile
 * at -O2 -G0 links 504 of 556 bytes at both placements, with 137 differing
 * words from +0x0. The rand relocation moves from +0xB0 to +0x9C.
 * Revisit live values across the repeated registry walks and verify local
 * bindings for the registry, signature table and spawn routine.
 */
struct Obj176790;
typedef struct Obj176790 Obj;

typedef struct {
    char pad_00[0x20];
    unsigned int signature;
    char pad_24[0x10];
} Template;

typedef struct {
    char pad_00[4];
    Template *templates;
    char pad_08[0x1C];
    unsigned int signature;
    char pad_28[0x14];
    unsigned char template_count;
    char pad_3D[7];
} ObjectGroup;

typedef struct {
    char pad_00[0x34];
    ObjectGroup *groups;
    unsigned int count;
} ObjectManager;

extern ObjectManager *D_002201B0;
extern const unsigned int D_0023A6B8[];
extern Obj *func_07F9D0(ObjectGroup *group, unsigned int signature, Obj *reference, int slot);
extern int rand(void);

static __inline__ ObjectGroup *FindGroup(ObjectManager *manager, unsigned int signature)
{
    ObjectGroup *group = manager->groups;
    unsigned int i;

    if (manager->count == 0)
        return 0;
    i = 0;
    do {
        if (group->signature == signature)
            return group;
        ++group;
    } while (++i < manager->count);
    return 0;
}

Obj *func_17B010(Obj *reference, int kind)
{
    ObjectGroup *group = FindGroup(D_002201B0, 0x6ECFA8DBu);
    Obj *result;

    if (!group)
        return 0;
    if (kind < 0) {
        unsigned int count = group->template_count;
        unsigned int i, index;

        if (!count)
            return 0;
        index = rand() % (int)count;
        for (i = 0; i < count; ++i) {
            unsigned int signature = group->templates[index].signature;
            ObjectGroup *active_group = FindGroup(D_002201B0, 0x6ECFA8DBu);

            if (active_group) {
                result = func_07F9D0(active_group, signature, reference, 0xFF);
                if (result)
                    return result;
            }
            index = (index + 1) % count;
        }
        return 0;
    }
    {
        unsigned int signature = D_0023A6B8[kind];
        ObjectGroup *active_group = FindGroup(D_002201B0, 0x6ECFA8DBu);
        if (active_group)
            return func_07F9D0(active_group, signature, reference, 0xFF);
    }
    return 0;
}
