/* USA LEVEL_01:0x07D9E8. Walk the active instance lists and run update callbacks. */
typedef struct { float x, y, z, w; } Vec4;
typedef struct Instance Instance;
typedef struct InstanceClass InstanceClass;

typedef struct {
    char pad00[0x96C];
    float change_marker;
} PlayerState;

typedef struct {
    PlayerState *main_player;
    char *other_player;
    unsigned int flags;
} UpdateContext;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
    char pad40[8];
    void (*begin)(InstanceClass *);
    char pad4C[0x14];
    void (*update)(Instance *, UpdateContext *, float);
    void (*end)(InstanceClass *);
} InstanceOps;

struct Instance {
    char pad00[0x30];
    Vec4 position;
    InstanceClass *related;
    char pad44[0x20];
    unsigned int flags;
    char pad68[0xE];
    unsigned char update_radius;
    char pad77[9];
};

struct InstanceClass {
    char pad00[0xC];
    Instance *instances;
    InstanceOps *ops;
    char pad14[8];
    void (*update)(Instance *, float);
    char pad20[0x10];
    unsigned int instance_count;
    char pad34[0xB];
    unsigned char group;
    unsigned short active_count;
    unsigned short pending_count;
};

typedef struct {
    char pad00[0x34];
    InstanceClass *classes;
    unsigned int class_count;
} LevelData;

extern LevelData *D_00206D90;
extern PlayerState D_00235140;
extern unsigned char D_001F616D;
extern int D_0023AB90, D_0023A88C, D_0023AD18;
extern void func_082AF0(void);
extern void func_01A2A0(Vec4 *position);
extern char *func_0011D8(void);
extern void func_07C7D0(char *instance);
extern void func_01B770(unsigned int unused);

void func_07D9E8(float step)
{
    UpdateContext context;
    Vec4 observer;
    float marker;
    InstanceClass *type, *end;

    if (!D_00206D90)
        return;
    marker = D_00235140.change_marker;
    func_082AF0();
    D_0023AB90 = 0;
    D_0023A88C = 0;
    D_0023AD18 = 0;
    func_01A2A0(&observer);
    context.other_player = func_0011D8();
    context.main_player = &D_00235140;
    context.flags = 0;

    type = D_00206D90->classes;
    end = type + D_00206D90->class_count;
    for (; type != end; type++) {
        InstanceOps *ops = type->ops;
        int remaining;
        unsigned int extra;
        Instance *it, *limit;

        if (ops->begin)
            ops->begin(type);
        remaining = type->active_count + type->pending_count;
        if (!(ops->flags & 0x80) && remaining) {
            extra = !D_001F616D &&
                    ((1U << (type->group & 31)) & 0x242U) ? 0x10U : 0;
            it = type->instances;
            limit = it + type->instance_count;
            for (; it != limit; it++) {
                unsigned int flags = it->flags | extra;

                if (flags & 1) {
                    unsigned int radius = it->update_radius;
                    if (radius) {
                        float x = it->position.x - observer.x;
                        float y = it->position.y - observer.y;
                        float z = it->position.z - observer.z;
                        if (!((float)(radius * radius) < x * x + y * y + z * z) &&
                            !(flags & 0x10)) {
                            type->update(it, step);
                            if (ops->update)
                                ops->update(it, &context, step);
                        }
                    } else if (!(flags & 0x10)) {
                        type->update(it, step);
                        if (ops->update)
                            ops->update(it, &context, step);
                    }
                } else {
                    unsigned int state = (it->flags >> 1) & 3;
                    if (state == 0)
                        continue;
                    if (state == 1 && it->related)
                        it->related->pending_count--;
                    it->flags = (it->flags & ~6U) | (((state - 1) & 3) << 1);
                    if (!(it->flags & 6))
                        func_07C7D0((char *)it);
                }
                if (--remaining == 0)
                    break;
            }
        }
        if (ops->end)
            ops->end(type);
    }
    /* The timer reset ignores its argument. This caller leaves it unspecified. */
    if (!(marker == D_00235140.change_marker))
        func_01B770(0);
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 748 of 752 retail bytes.
 * First differing word at +0x18 (GPR/FPR save order).
 * Verify the optional global-object branch and reconcile the reset call with the original lack of argument setup.
 */
