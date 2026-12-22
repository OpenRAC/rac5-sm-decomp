/* RAC5 role
 * Symbol: func_1CADD8
 * Name: StartTimedAttachment
 * Kind: descriptive
 * Subsystem: Objects / Timed attachment
 * Confidence: medium
 * Behavior: Starts a timed attachment on an object. While the timer is still
 *   above zero nothing happens and 0 is returned. Otherwise the object is
 *   tinted, the timer is set to 1, a linked copy is spawned from the model
 *   entry 0x69657FF4 and stored in the state, and the object is paused. The
 *   copy takes the transform of the object, scaled by a direction vector and
 *   by a factor derived from the timer, is raised by the fourth direction
 *   value, the start sound is played and 1 is returned.
 * Evidence: The function that ticks this state uses the same scale curve.
 *   func_0844E0 creates an object from a table entry, func_13A300 scales a
 *   matrix and func_088940 starts a positional sound with a handle. What the
 *   attachment represents is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1CADD8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1CADD8 */
typedef struct {
    char b[64];
} Mat;

typedef struct {
    Mat m;
    char pad40[0x28];
    unsigned int color;
} Obj;

typedef struct {
    float t;
    Obj *link;
    void *voice;
} State;

typedef struct {
    char pad0[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad0[0x34];
    Entry *arr;
    unsigned int count;
} Tab;

typedef struct {
    Tab *table;
} Models;

typedef struct {
    char pad0[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

typedef struct {
    char pad0[0xC];
    Sound *start;
} SoundSet;

extern Models D_0024FC50;
extern SoundSet D_003E5490;

extern Obj *func_0844E0(Entry *e, unsigned int variant, Obj *owner, int alpha);
extern void func_08A7C0(void *owner, int paused, int unused);
extern void func_13A300(int a, Mat *m, float x, float y, float z);
extern void func_088940(Obj *o, Sound *sound, void **handle, int b, int c, int d, int e, int f, float f1, float f2, float f3, float f4);

static __inline__ Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50.table->count; i++) {
        if (D_0024FC50.table->arr[i].key == key)
            return &D_0024FC50.table->arr[i];
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int id, unsigned int variant, Obj *owner, int alpha)
{
    Entry *e = FindEntry(id);

    if (e == 0)
        return 0;
    return func_0844E0(e, variant, owner, alpha);
}

static __inline__ float FadeScale(float t)
{
    if (0.8999999761581421f < t)
        return 1.0f - (t - 0.8999999761581421f) / 0.10000002384185791f;
    return t / 0.8999999761581421f * 0.699999988079071f + 0.30000001192092896f;
}

static __inline__ void ScaleVec(float *d, float *s, float k)
{
    d[0] = k * s[0];
    d[1] = k * s[1];
    d[2] = k * s[2];
}

static __inline__ void PlaceScaled(Obj *o, Obj *from, float *v)
{
    o->m = from->m;
    func_13A300(0, &o->m, v[0], v[1], v[2]);
}

static __inline__ void PlayStart(Obj *obj, void **handle)
{
    Sound *sound = D_003E5490.start;

    if (sound)
        func_088940(obj, sound, handle, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

int func_1CADD8(Obj *obj, State *st, float *dir)
{
    float v[3];
    Obj *link;

    if (0.0f < st->t)
        return 0;
    obj->color = 0xFFFF7F7F;
    st->t = 1.0f;
    st->link = Spawn(0x69657FF4, 0x720FC33F, obj, 0xFF);
    func_08A7C0(obj, 1, 0);
    ScaleVec(v, dir, FadeScale(st->t));
    link = st->link;
    PlaceScaled(link, obj, v);
    ((float *)&link->m)[13] += dir[3];
    PlayStart(obj, &st->voice);
    return 1;
}
