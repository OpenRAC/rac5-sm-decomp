/* USA REL, pinned compiler and linker.
 * 908/944 text bytes, first difference 0x8.
 * Packed table first difference 0x0.
 * Revisit the allocation branch's live actor and state-data values after separating the keyed sound record.
 */
/* Inside Clank state transition. Case 4 and out-of-range states still write
 * the requested state. Repeating the current state leaves it untouched.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int x, y, z;
} ThreeWords;

typedef struct {
    unsigned char pad00[0x18];
    unsigned char flags;
    unsigned char pad19[3];
} EffectEntry;

typedef struct {
    unsigned char pad00[0x58];
    EffectEntry *entries;
} EffectOwner;

typedef struct {
    unsigned char pad00[8];
    float f08, f0c;
    unsigned char pad10[0x0c];
    float f1c, f20, f24;
    unsigned char pad28[4];
    EffectOwner *effects;
    unsigned char pad30[0x28];
    Vec3 stored_position;
    unsigned char entry_index;
} StateData;

typedef struct {
    unsigned char pad00[0x10];
    Vec3 forward;
    unsigned char pad1c[0x14];
    Vec3 position;
    unsigned char pad3c[9];
    unsigned char state, counter;
    unsigned char pad47[0x0d];
    StateData *data;
    unsigned char pad58[0x0c];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
} Actor;

typedef struct {
    unsigned char pad00[0x14];
    float f14, f18, f1c, f20;
} Sound;

typedef struct {
    unsigned char pad00[4];
    float f04, f08;
    unsigned char pad0c[0x10];
} EffectContext;

typedef struct Voice Voice;

extern EffectContext D_001F2710;
extern int D_001F272C;
extern const ThreeWords D_00201A88;
extern int rand(void);
extern void func_160648(EffectOwner *owner, int index);
extern void func_0797A8(Actor *actor, unsigned int index, float blend,
                        int arg, int mode, float offset);
extern void func_18B840(Actor *actor);
extern void func_072418(void *context, void *object, int mode,
                        const ThreeWords *first, const ThreeWords *second);
extern void func_07D450(Actor *actor, int sound, Voice **handle, int loop,
                        int arg4, int arg5, unsigned char priority, int arg7,
                        float f0, float f1, float f2, float f3);
extern int func_1607E0(EffectOwner *owner, Actor *actor, int extra, float f0, float f1);
extern void func_1604D0(EffectOwner *owner, int index);

void func_18B490(Actor *actor, unsigned char state)
{
    StateData *data = actor->data;
    Vec3 offset;
    Sound *sound;

    if (actor->state == state)
        return;

    if (actor->state == 9 && (data->effects->entries[data->entry_index].flags & 1))
        func_160648(data->effects, data->entry_index);

    switch (state) {
    case 4:
        break;
    case 5:
        func_0797A8(actor, 4, 0.125f, 0, 1, 0.0f);
        actor->counter = 0;
        func_18B840(actor);
        break;
    case 6:
        actor->flags |= 0xC20;
        actor->timer = ((float)rand() * (1.0f / 2147483648.0f)) * 1.5f + 1.5f;
        break;
    case 7:
        actor->position.x = data->stored_position.x;
        actor->position.y = data->stored_position.y;
        actor->position.z = data->stored_position.z;
        offset.x = actor->position.x + actor->forward.x * 3.0f;
        offset.y = actor->position.y + actor->forward.y * 3.0f;
        offset.z = actor->position.z + actor->forward.z * 3.0f;
        func_072418(&D_001F2710, actor, 1, &D_00201A88, (const ThreeWords *)&offset);
        sound = (Sound *)D_001F272C;
        if (sound)
            func_07D450(actor, (int)sound, 0, 0, 0, 0, 0, 1,
                        sound->f14, sound->f18, sound->f1c, sound->f20);
        actor->timer = D_001F2710.f04 + D_001F2710.f08 - 0.1f;
        break;
    case 8:
        offset.x = actor->position.x + actor->forward.x * 3.0f;
        offset.y = actor->position.y + actor->forward.y * 3.0f;
        offset.z = actor->position.z + actor->forward.z * 3.0f;
        func_072418(&D_001F2710, actor, 0, &D_00201A88, (const ThreeWords *)&offset);
        sound = (Sound *)D_001F272C;
        if (sound)
            func_07D450(actor, (int)sound, 0, 0, 0, 0, 0, 1,
                        sound->f14, sound->f18, sound->f1c, sound->f20);
        actor->timer = D_001F2710.f08;
        break;
    case 9:
        if (data->entry_index == 255)
            data->entry_index = func_1607E0(data->effects, actor, (int)data, 0.7f, 1.2f);
        func_0797A8(actor, 3, 0.125f, 0, 1, 0.0f);
        actor->counter = 0;
        func_1604D0(data->effects, data->entry_index);
        break;
    case 11:
        func_0797A8(actor, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 10:
        func_0797A8(actor, 1, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        data->f1c = 0.0f;
        data->f24 = 0.0f;
        data->f20 = 0.0f;
        data->f08 = 0.0f;
        data->f0c = 0.0f;
        func_0797A8(actor, 6, 0.125f, 0, 1, data->f1c);
        break;
    }

    actor->state = state;
}
