/* RAC5 role
 * Symbol: func_17B010
 * Name: SpawnFromTemplateSet
 * Kind: descriptive
 * Subsystem: Actors / Spawn
 * Confidence: high
 * Behavior: Creates an object at a reference object from the set with class
 *   id 0x6ECFA8DB. A non-negative kind selects the template key from a table.
 *   A negative kind starts at a random template of the set and tries each one
 *   in turn, wrapping around, until a creation succeeds. Returns the new
 *   object, or 0 when the set is missing or nothing could be created.
 * Evidence: func_07F9D0 is the creation call used across the level and takes
 *   the set, a template key, the reference and 0xFF. rand is taken modulo the
 *   template count at 0x3C, the loop tries at most that many templates, and
 *   D_0023A6B8 is read as a table of keys indexed by the kind.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17B010; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17B010 */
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

static __inline__ ObjectGroup *FindGroup(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_002201B0->count; i++) {
        if (D_002201B0->groups[i].signature == signature)
            return &D_002201B0->groups[i];
    }
    return 0;
}

static __inline__ Obj *Create(unsigned int signature, unsigned int key, Obj *reference, int slot)
{
    ObjectGroup *group = FindGroup(signature);

    if (group == 0)
        return 0;
    return func_07F9D0(group, key, reference, slot);
}

Obj *func_17B010(Obj *reference, int kind)
{
    ObjectGroup *group = FindGroup(0x6ECFA8DB);

    if (group == 0)
        return 0;
    if (kind < 0) {
        unsigned int count = group->template_count;
        unsigned int index = count ? rand() % (int)count : 0;
        unsigned int i;

        for (i = 0; i < count; i++) {
            Obj *result = Create(0x6ECFA8DB, group->templates[index].signature, reference, 0xFF);

            if (result != 0)
                return result;
            index = (index + 1) % count;
        }
        return 0;
    }
    return Create(0x6ECFA8DB, D_0023A6B8[kind], reference, 0xFF);
}
