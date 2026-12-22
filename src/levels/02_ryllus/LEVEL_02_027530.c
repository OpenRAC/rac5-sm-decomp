/* RAC5 role
 * Symbol: func_027530
 * Name: IsPathClearOfUnflagged
 * Kind: descriptive
 * Subsystem: Collision / Path tests
 * Confidence: medium
 * Behavior: Tests a ray of a given length. Returns 0 when the ray meets the
 *   level mesh. Otherwise it collects up to sixteen contacts along the ray and
 *   returns 0 when one of them is not of kind 2 or belongs to a class without
 *   flag 0x800; returns 1 in all other cases.
 * Evidence: func_11C4E8 is the ray query against the grid D_0021BD5C and
 *   func_021948 fills the 24-byte contact records with a mask of 0x68. The
 *   caller at 0x026D38 passes an object position, a normalized direction and
 *   the distance to a point. The meaning of class flag 0x800 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x027530; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x027530 */
typedef struct CollisionMesh CollisionMesh;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} ClassInfo;

typedef struct {
    char pad00[0x10];
    ClassInfo *info;
} Class;

typedef struct {
    char pad00[0x40];
    Class *cls;
} Object;

typedef struct {
    float normal[3];
    unsigned int surface;
    Object *object;
    int hit_kind;
} Contact;

extern CollisionMesh *D_0021BD5C;

extern int func_11C4E8(float distance, float *hit_distance, float *normal, unsigned int *surface, const float *origin,
                       const float *direction, const CollisionMesh *mesh, unsigned int reject_flags);
extern int func_021948(Contact *contacts, int capacity, const float *origin, const float *direction, float distance,
                       int filter_mask, int filter_value);

int func_027530(const float *origin, const float *direction, float distance)
{
    Contact contacts[16];
    float hit_distance;
    Contact *contact;
    int count;
    int i;

    if (func_11C4E8(distance, &hit_distance, contacts[0].normal, &contacts[0].surface, origin, direction, D_0021BD5C, 0) != 0)
        return 0;
    count = func_021948(contacts, 16, origin, direction, distance, 0x68, 0);
    if (count != 0) {
        for (i = 0; i < count; i++) {
            contact = &contacts[i];
            if (contact->hit_kind != 2 || (contact->object->cls->info->flags & 0x800) == 0)
                return 0;
        }
    }
    return 1;
}
