/* USA LEVEL_19.REL, 0x16A280.
 * Pinned GNU EE and SN link.
 * The indexed record search links 200/192 bytes with 49 differing words from +0x4.
 * Retained for comparison with the cursor form after recovering the original early returns.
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
    Group *group = 0;
    unsigned int i;
    Group *groups = D_001B5A20->groups;
    unsigned int count = D_001B5A20->group_count;

    for (i = 0; i < count; ++i) {
        if (groups[i].tag == 0xEEC6E8BFu) {
            group = &groups[i];
            break;
        }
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
