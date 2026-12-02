/* LEVEL_01:0x1428F8 -- draws an enabled object's attached model and
 * restores the saved draw-state word after clearing its color override.
 *
 * Pinned -O2 -G0 link: 228/228 bytes, 13 differing words at LEVEL_01,
 * first at +0x68 (retained flags register). Reopen with a measured
 * original flags layout that accounts for the bit test and color reload,
 * then qualify the data and call roles at the other placements.
 */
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

typedef union {
    int word;
    struct {
        unsigned int lower : 6;
        unsigned int override_color : 1;
        unsigned int upper : 25;
    } bits;
} DrawFlags;

typedef struct {
    char pad_00[0x58];
    Records *records;
    char pad_5C[8];
    DrawFlags flags;
    unsigned int color;
} Object;

extern unsigned int D_001F63D4;
extern void func_08CD00(unsigned int value);
extern int func_07F0F0(void *object, int unused, int selector, int flag);

void func_1428F8(int view, Object *object)
{
    DrawFlags flags = object->flags;
    RenderTarget *target;
    unsigned int color;
    unsigned int saved;

    if ((flags.word & 1) == 0) {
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
    flags.bits.override_color = (color & 0xFFFFFF) != 0;
    object->flags = flags;
    if (flags.bits.override_color) {
        D_001F63D4 = color;
        func_08CD00(object->color);
    }
    func_07F0F0(object, -1, -1, (object->flags.word >> 19) & 1);
    object->color = 0;
    object->flags.bits.override_color = 1;
    D_001F63D4 = saved;
}
