/* RAC5 role
 * Symbol: func_19FBC0
 * Name: ActivateClankHelpManager
 * Kind: descriptive
 * Subsystem: Actors / Level 02 help manager
 * Confidence: high
 * Behavior: Activation callback of the level's Clank help manager. It
 *   converts nineteen stored offsets into pointers relative to D_0021BD54, in
 *   order. Object links must also have an instance, otherwise the link is
 *   cleared. The function returns 0 at the first missing link and 1 when all
 *   are resolved.
 * Evidence: The body is the activate slot of Level02ClankHelpManager, and
 *   the same base D_0021BD54 is used by the other activation callbacks of the
 *   level to resolve links. What each link refers to is still unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x19FBC0; one complete USA placement
 */

/* LEVEL_02.REL:0x19FBC0 */
typedef struct {
    char pad_00[0x40];
    int instance;
} Object;

typedef struct {
    int object_00;
    int data_04;
    int object_08;
    int data_0C;
    int data_10;
    int data_14;
    int object_18;
    int data_1C;
    int object_20;
    int object_24;
    int object_28;
    int object_2C;
    int data_30;
    int object_34;
    int data_38;
    int data_3C;
    int data_40;
    int data_44;
    int data_48;
} HelpLinks;

typedef struct {
    char pad_00[0x54];
    HelpLinks *links;
} HelpManager;

extern char *D_0021BD54;

static __inline__ int ResolveObject(int *link)
{
    Object *object;

    if (*link == 0)
        return 0;
    object = (Object *)(D_0021BD54 + *link);
    if (object->instance == 0) {
        *link = 0;
        return 0;
    }
    *link = (int)object;
    return 1;
}

static __inline__ int ResolveData(int *link)
{
    if (*link == 0)
        return 0;
    *link = (int)(D_0021BD54 + *link);
    return 1;
}

int func_19FBC0(HelpManager *manager)
{
    HelpLinks *links;

    links = manager->links;
    if (!ResolveObject(&links->object_00))
        return 0;
    if (!ResolveData(&links->data_04))
        return 0;
    if (!ResolveObject(&links->object_08))
        return 0;
    if (!ResolveData(&links->data_0C))
        return 0;
    if (!ResolveData(&links->data_10))
        return 0;
    if (!ResolveData(&links->data_14))
        return 0;
    if (!ResolveObject(&links->object_18))
        return 0;
    if (!ResolveData(&links->data_1C))
        return 0;
    if (!ResolveObject(&links->object_20))
        return 0;
    if (!ResolveObject(&links->object_24))
        return 0;
    if (!ResolveObject(&links->object_28))
        return 0;
    if (!ResolveObject(&links->object_2C))
        return 0;
    if (!ResolveData(&links->data_30))
        return 0;
    if (!ResolveObject(&links->object_34))
        return 0;
    if (!ResolveData(&links->data_38))
        return 0;
    if (!ResolveData(&links->data_3C))
        return 0;
    if (!ResolveData(&links->data_40))
        return 0;
    if (!ResolveData(&links->data_44))
        return 0;
    return ResolveData(&links->data_48);
}
