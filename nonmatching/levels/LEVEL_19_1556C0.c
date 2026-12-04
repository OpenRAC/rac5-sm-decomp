/* USA LEVEL_19:0x1556C0. Updates the target decision and the
 * corresponding collision entry, then applies the resulting mode.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct Obj Obj;
typedef struct {
    char pad00[0xc];
    void *part_c, *part_10, *part_14;
    char pad18[0x1c];
} Descriptor;
typedef struct {
    char pad00[4];
    Descriptor *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;
typedef struct {
    unsigned short index;
    unsigned char pad02, active_group;
    Obj *anchor;
    Vec3 start, end;
    unsigned char next_group, pad21;
    unsigned short extra_flags;
    char pad24[0x1c];
    Obj *target;
} State;
typedef struct {
    Obj *obj;
    char pad04[0x18];
} GroupEntry;
typedef struct {
    char pad00[0x58];
    GroupEntry *entries;
} Group;
typedef struct {
    float x, z;
    char pad08[0x28];
    Group *group;
    unsigned char pad34, special;
    char pad36[2];
    void *target_test;
} Link;
typedef struct { char data[0x68]; } CollisionGroup;

struct Obj {
    char pad00[0x20];
    Vec3 forward;
    char pad2c[4];
    Vec3 position;
    char pad3c[4];
    Model *model;
    unsigned char descriptor, mode;
    char pad46[0xe];
    Link *link;
    State *state;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern CollisionGroup D_001DE578[];
extern float D_001C3A20;
extern float D_001BEF68[];
extern float D_001D59C0[];
extern int func_076698(void *, const Vec3 *);
extern int func_1548F0(Obj *);
extern void func_02DC20(float, char *, char *, float *, unsigned long);
extern int func_02E2F8(Link *, Obj *, float *, Vec3 *, int);
extern void func_0868F0(CollisionGroup *, unsigned int);
extern void func_086308(CollisionGroup *, State *, const Vec3 *, const Vec3 *, unsigned int);
extern int func_1555C8(Obj *);
extern void func_154A90(Obj *, unsigned char, int);

static __inline__ float NormalizeXZ(float *x, float *z)
{
    float square = *x * *x + *z * *z;
    float length, scale;

    if (square < 2.384185791015625e-7f)
        return 0.0f;
    length = __builtin_sqrtf(square);
    scale = 1.0f / length;
    *x = scale * *x;
    *z = scale * *z;
    return length;
}

void func_1556C0(Obj *obj)
{
    Link *link = obj->link;
    State *state = obj->state;
    Obj *anchor;
    Descriptor *descriptor;
    unsigned int flags;
    unsigned char group;
    unsigned int i;
    Vec3 start __attribute__((aligned(16)));
    Vec3 end __attribute__((aligned(16)));

    if (link->target_test && !func_076698(link->target_test, &state->target->position)) {
        state->target = 0;
        func_154A90(obj, obj->mode, 3);
        return;
    }
    if (obj->timer <= 0.0f) {
        int decision = func_1548F0(obj);
        func_154A90(obj, obj->mode, decision);
        return;
    }

    link->x = state->target->position.x;
    link->z = state->target->position.z;
    if (link->special)
        func_02DC20(D_001C3A20, (char *)link, (char *)obj, D_001D59C0, 0);
    else
        func_02E2F8(link, obj, D_001BEF68, &obj->forward, 0);

    anchor = state->anchor;
    start.x = state->start.x + anchor->position.x;
    start.y = state->start.y + anchor->position.y;
    start.z = state->start.z + anchor->position.z;
    end.x = state->end.x + anchor->position.x;
    end.y = state->end.y + anchor->position.y;
    end.z = state->end.z + anchor->position.z;
    descriptor = &anchor->model->entries[anchor->descriptor];
    flags = (anchor->flags & 0x1420) | 1;
    if (descriptor->part_c)
        flags |= 0x80;
    if (descriptor->part_10)
        flags |= 0x100;
    if (descriptor->part_14)
        flags |= 0x200;
    if (anchor->model->mode == 1)
        flags |= 0x800;
    if (anchor->flags & 8)
        flags |= 0x400;
    flags |= state->extra_flags;
    group = state->next_group;
    if (state->index != 0xffff) {
        func_0868F0(&D_001DE578[state->active_group], state->index);
        state->index = 0xffff;
    }
    state->active_group = group;
    func_086308(&D_001DE578[group], state, &start, &end, flags);

    if (func_1555C8(obj)) {
        func_154A90(obj, obj->mode, 11);
        return;
    }
    start.x = state->target->position.x - obj->position.x;
    start.y = state->target->position.z - obj->position.z;
    NormalizeXZ(&start.x, &start.y);
    if (start.x * obj->forward.x + start.y * obj->forward.z <= 0.0f)
        func_154A90(obj, obj->mode, 10);

    if (!link->group)
        return;
    for (i = 0; i < 12; ++i) {
        Obj *member = link->group->entries[i].obj;
        if (member && member->model == obj->model && member->mode == 15) {
            float length;
            end.x = member->position.x - obj->position.x;
            end.y = member->position.z - obj->position.z;
            length = NormalizeXZ(&end.x, &end.y);
            if (length < 2.5f && 0.699999988079071f <= end.x * obj->forward.x + end.y * obj->forward.z) {
                func_154A90(obj, obj->mode, 10);
                return;
            }
        }
    }
}

/* Local comparison with pinned.
 * LEVEL_19 1152/1220 bytes, 300 differing words, first at +0x0.
 * Reopening condition
 * Compare the control flow before 086308 and both inline normalizations. The
 * divpad compiler emitted an internal sqrt instruction recognition error on
 * this form.
 */
