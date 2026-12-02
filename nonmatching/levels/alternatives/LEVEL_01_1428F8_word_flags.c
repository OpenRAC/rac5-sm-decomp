typedef struct {
    char pad_00[0x64];
    unsigned int flags;
} RenderTarget;

typedef struct {
    char pad_00[0x59C];
    RenderTarget *target;
} FirstRecord;

typedef struct {
    FirstRecord *first;
} Records;

typedef struct {
    char pad_00[0x58];
    Records *records;
    char pad_5C[8];
    unsigned int flags;
    unsigned int color;
} Object;

extern unsigned int D_001F63D4;
extern void func_08CD00(unsigned int value);
extern int func_07F0F0(void *object, int unused, int selector, int flag);

void func_1428F8(int view, Object *object)
{
    unsigned int flags = object->flags;
    RenderTarget *target;
    unsigned int color;
    unsigned int saved;

    if ((flags & 1) == 0) {
        return;
    }
    target = object->records->first->target;
    if (target == 0) {
        return;
    }
    if ((target->flags & 0x200) == 0) {
        return;
    }
    if ((target->flags & 0x20) != 0) {
        return;
    }

    color = object->color;
    saved = D_001F63D4;
    object->flags = (flags & ~0x40u) | (((color & 0xFFFFFF) != 0) << 6);
    if (object->flags & 0x40) {
        D_001F63D4 = color;
        func_08CD00(object->color);
    }
    func_07F0F0(object, -1, -1, (object->flags >> 19) & 1);
    object->color = 0;
    object->flags |= 0x40;
    D_001F63D4 = saved;
}
