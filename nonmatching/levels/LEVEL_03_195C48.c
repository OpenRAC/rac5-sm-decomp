/* USA LEVEL_03.REL:0x195C48, 984 bytes. Activate the effect, emit the
 * configured particles and release the existing pool entry.
 * Pinned / gnu-ee-trial, -quiet -O2 -G0: 972 bytes, 211 differing
 * words, first at +0x04. The rand call sites are displaced. Reopen
 * with reviewed particle-call types and the float values live across rand.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    int data;
    void (*notify)(void *);
    void *notifyArg;
} Effect;

typedef struct {
    char pad00[0x61];
    unsigned char flags;
} Child;

typedef struct {
    Child *child;
} Record;

typedef struct {
    Vec3 direction;
    char pad0C[0x39];
    unsigned char state;
    char pad46[0xE];
    Record *record;
    Effect *effect;
    char pad5C[8];
    unsigned int flags;
} Obj;

typedef struct {
    char pad00[0x14];
    float a, b, c, d;
} Sound;

typedef struct {
    char pad00[0x68];
} Pool;

extern Sound *D_002214EC;
extern unsigned int D_002214E4;
extern Vec3 D_002214A0;
extern float D_003B1EA8;
extern float D_003B1EAC;
extern float D_002214B8;
extern float D_002214BC;
extern float D_002214C0;
extern float D_002214C4;
extern float D_002214C8;
extern float D_002214CC;
extern float D_002214D0;
extern float D_002214D4;
extern float D_002214D8;
extern void *D_002214DC;
extern float D_002214E0;
extern Pool D_0024A578[];

extern int rand(void);
extern void func_0807B0(Obj *, int, void *, int, int, int, unsigned char,
                        int, float, float, float, float);
extern void func_124060(Vec3 *, const Obj *, const Vec3 *);
extern void func_0E4A30(int, Vec3 *, Vec3 *, void *, float, float, float,
                        float, float, float, float, int, int, float, int,
                        int, int, void *);
extern void func_095488(Pool *, unsigned int);

static __inline__ float SampleRange(float edge)
{
    return edge + (-edge - edge) * ((float)rand() * 4.656612873077393e-10f);
}

void func_195C48(Obj *obj)
{
    Record *record = obj->record;
    Effect *effect = obj->effect;
    Sound *sound;
    unsigned int i;
    Vec3 offset;
    Vec3 velocity;
    float spread, width, length, lifetime;
    float speed;

    if (effect->notify != 0)
        effect->notify(effect->notifyArg);
    sound = D_002214EC;
    if (sound != 0) {
        func_0807B0(obj, (int)sound, 0, 0, 0, 0, 0, 1,
                     sound->a, sound->b, sound->c, sound->d);
    }
    obj->state = 1;
    obj->flags |= 0x28;
    record->child->flags |= 1;
    for (i = 0; i < D_002214E4; i++) {
        offset.x = 0.0f;
        offset.y = SampleRange(D_003B1EA8);
        offset.z = SampleRange(D_003B1EAC);
        offset.x += D_002214A0.x;
        offset.y += D_002214A0.y;
        offset.z += D_002214A0.z;
        func_124060(&offset, obj, &offset);
        speed = -D_002214B8;
        velocity.x = speed * obj->direction.x;
        velocity.y = speed * obj->direction.y;
        velocity.z = speed * obj->direction.z;
        velocity.y += SampleRange(D_002214BC);
        velocity.z += SampleRange(D_002214C0);
        spread = SampleRange(D_002214E0);
        width = SampleRange(D_002214D4);
        length = SampleRange(D_002214D8);
        lifetime = SampleRange(D_002214C4);
        func_0E4A30(0, &offset, &velocity, D_002214DC, lifetime, D_002214C8,
                     D_002214CC, D_002214D0, width, length, 1.0f, 1,
                     (i & 1) ? 0x11 : 0x12, spread, 1, 0, 0, (void *)-1);
    }
    effect = obj->effect;
    if (effect->handle != 0xFFFF) {
        func_095488(&D_0024A578[effect->pool], effect->handle);
        effect->handle = 0xFFFF;
    }
}
