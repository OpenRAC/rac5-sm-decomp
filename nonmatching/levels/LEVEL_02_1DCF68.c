/* USA Rykan V hit callback. Apply the selected modifier and preserve the
 * original target callback result and hit-list insertion order.
 */
typedef struct Item Item;
typedef struct Obj Obj;
typedef struct Voice Voice;
typedef struct GDE_Sound GDE_Sound;

typedef int (*Handler)(float damage, Item *target, int element, int hitClass,
                       float *position, float *direction, Item *source);

typedef struct {
    char pad0[0x20];
    Handler handler;
} Cls;

struct Item {
    char pad0[0x30];
    float position[4];
    Cls *cls;
    char pad44[2];
    unsigned char modifier;
    char pad47[0x11];
    struct HitList *hits;
    char pad5C[0xA4];
    short type;
    char pad102[0x4CE];
    int mode;
};

struct HitList {
    Item *owner;
    Item *target[49];
    char padC8[2];
    unsigned char next;
};

typedef struct {
    char pad0[0xC];
    float w;
} S;

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

typedef struct {
    char pad0[0x14];
    float volume;
    float pitch;
    float attenuation;
    float range;
} SoundInfo;

extern float D_00241840[][11];
extern DamageInfo D_0022DCD8[];
extern float sqrtf(float);
extern int func_027F08(void);
extern int func_028AE8(void);
extern unsigned int func_1E8AA8(void);
extern void func_087050(void *object, S *position, int point, int offset);
extern unsigned int func_137910(float *position, int index, Item *skip,
                               int record, int mask, int p6, int p7, int p8);
extern long long func_07AA10(char *target);
extern void func_07AC28(int target, int index, int a, int b, float extra);
extern void func_1E8AB8(void);
extern void func_0F5AE0(unsigned int index, float *position);
extern unsigned int func_024B98(unsigned int index);
extern void func_0872A0(Obj *object, GDE_Sound *sound, Voice **handle,
                       int loop, int mode, int b1, unsigned char priority,
                       int b0, float f0, float f1, float f2, float f3);
extern void func_07B7F0(int owner, Obj *target, int code, int extra, float duration);
extern Obj *func_1A73A8(float scale, int owner, Obj *target, int enabled);

int func_1DCF68(Item *source, Item *target, float *point)
{
    struct HitList *hits = source->hits;
    Item *owner = hits->owner;
    int level = func_027F08() - 1;
    int variant = func_028AE8();
    float damage = D_00241840[variant][level];
    float direction[4];
    float at[4];
    float length2;
    int result;

    if (owner->mode == 13)
        damage = 0.0f;
    else if (source->modifier == 0 && owner->type == 18)
        damage *= 1.6f;

    direction[0] = target->position[0] - owner->position[0];
    direction[2] = target->position[2] - owner->position[2];
    direction[1] = 0.0f;
    direction[3] = 0.0f;
    length2 = direction[0] * direction[0] + direction[2] * direction[2];
    if (!(length2 < 0x1p-22f)) {
        float scale = 1.0f / sqrtf(length2);
        direction[0] *= scale;
        direction[2] *= scale;
    }

    at[0] = point[0];
    at[1] = point[1];
    at[2] = point[2];
    at[3] = 1.0f;
    result = target->cls->handler(damage, target, 2, 1, at, direction, source);
    hits->target[hits->next] = target;

    switch (owner->mode) {
    case 5:
        if (func_1E8AA8() != 0) {
            S location;
            SoundInfo *sound;

            func_087050(target, &location, 0, 0);
            if (target->cls->handler != 0) {
                DamageInfo *entry = &D_0022DCD8[246];
                float extra = entry->damage;
                if (entry->kind == 2)
                    extra *= 0.5f;
                target->cls->handler(extra, target, entry->element, entry->hitClass,
                                     (float *)&location, direction, source);
            }
            func_137910(at, 0xF7, source, (int)owner, 0, 0x129, 0x101, 0x36);
            if (func_07AA10((char *)target) != 0 && result != 0)
                func_07AC28((int)target, 0xF8, 0, 0, 0.0f);
            func_1E8AB8();
            func_0F5AE0(13, (float *)&location);
            sound = (SoundInfo *)func_024B98(4);
            if (sound != 0) {
                func_0872A0((Obj *)source, (GDE_Sound *)sound, 0, 0, 0, 0, 0, 1,
                            sound->volume, sound->pitch, sound->attenuation,
                            sound->range);
            }
        }
        break;
    case 1:
        if (func_07AA10((char *)target) != 0 && result != 0)
            func_07AC28((int)target, 0xF0, 0, 0, 0.0f);
        break;
    case 13:
        if (func_07AA10((char *)target) != 0 && result != 0)
            func_07AC28((int)target, 0x101, 0, 0, 0.0f);
        func_07B7F0((int)owner, (Obj *)target, 0x102, 0, 180.0035858f);
        break;
    case 6:
        func_1A73A8(45.0f, (int)owner, (Obj *)target, 1);
        break;
    }
    hits->next++;
    return result;
}

/* GNU EE divpad differs at +0xFC and yields 1004 of 1044 bytes.
 * Revisit the live ranges of the aligned hit position and horizontal
 * direction after reviewing the four argument slots of the position helper.
 */
