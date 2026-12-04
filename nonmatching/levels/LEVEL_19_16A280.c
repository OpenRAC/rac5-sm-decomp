/* USA LEVEL_19.REL, 0x16A280..0x16A340.
 * Finds the first matching member for a player in the tagged group.
 * Pinned GNU EE and SN link: 176/192 bytes, 46 differing words,
 * first at +0x4. Recover the tag search's record and field cursor lifetimes
 * and the split between its two early returns before retrying.
 */

typedef struct {
    char pad00[0x40];
    struct Model *model;
    char pad44[2];
    unsigned char active;
    char pad47[0x11];
    struct MemberState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
} Member;

struct MemberState {
    void *player;
    char pad04[8];
    Member *target;
};

typedef struct {
    char pad00[0xC];
    Member *members;
    char pad10[0x14];
    unsigned int tag;
    char pad28[8];
    int member_count;
    char pad34[0x10];
} Group;

typedef struct {
    char pad00[0x34];
    Group *groups;
    unsigned int group_count;
} Scene;

extern Scene *D_001B5A20;

Member *func_16A280(void *player)
{
    Scene *scene = D_001B5A20;
    unsigned int count = scene->group_count;
    Group *group = 0;
    unsigned int i = 0;

    if (count != 0) {
        Group *entry = scene->groups;

        do {
            if (entry->tag == 0xEEC6E8BFu) {
                group = entry;
                break;
            }
            ++entry;
            ++i;
        } while (i < count);
    }
    if (group != 0) {
        Member *member = group->members;
        Member *end = member + group->member_count;

        for (; member != end; ++member) {
            if ((member->flags & 7) == 1 && member->active != 0 &&
                member->state->player == player)
                return member->state->target;
        }
    }
    return 0;
}
