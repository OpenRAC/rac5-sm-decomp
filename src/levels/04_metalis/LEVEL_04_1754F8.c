/* RAC5 role
 * Symbol: func_1754F8
 * Name: SpawnMotionObject
 * Kind: descriptive
 * Subsystem: Objects / Spawning
 * Confidence: medium
 * Behavior: Looks up the class record with id 0xEA0FA0A2 in the table of
 *   D_002201B0 and spawns an object from it at the given point with the
 *   default orientation of D_00231740. It stores the last argument as a time,
 *   starts a random sound with number 3 to 5, and fills the motion state from
 *   one of four preset records chosen by the third argument (presets 1 to 3
 *   also use smaller start values). It returns the object or 0.
 * Evidence: func_07F9D0 creates the pooled object from a class record and a
 *   matrix, func_000870 returns a sound record by number and func_083E30
 *   starts it on the object. The presets are D_00220F30, D_00220F58,
 *   D_00220F80 and D_00220FA8; the meaning of their fields is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1754F8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1754F8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 dir;
    Vec4 pos;
} Mat4;

typedef struct {
    char pad_00[0x24];
    unsigned int id_24;
    char pad_28[0x1C];
} ClassRec;

typedef struct {
    char pad_00[0x34];
    ClassRec *recs_34;
    unsigned int count_38;
} ClassTable;

typedef struct {
    float f_00;
    float f_04;
    float f_08;
    int i_0C;
    int i_10;
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Preset;

typedef struct {
    float f_00;
    float f_04;
    Preset preset_08;
    char pad_2C[0x214];
    float f_240;
    float f_244;
    int i_248;
    float f_24C;
    unsigned int mode_250;
} State;

typedef struct {
    char pad_00[0x45];
    unsigned char b_45;
    char pad_46[0x12];
    State *state_58;
} Obj;

typedef struct {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Sound;

extern Mat4 D_00231740;
extern ClassTable *D_002201B0;
extern Preset D_00220F30;
extern Preset D_00220F58;
extern Preset D_00220F80;
extern Preset D_00220FA8;

extern int rand(void);
extern Sound *func_000870(unsigned int index);
extern Obj *func_07F9D0(ClassRec *rec, void *arg, Mat4 *mat, int flags);
extern void func_083E30(Obj *o, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);

static __inline__ ClassRec *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_002201B0->count_38; i++) {
        if (D_002201B0->recs_34[i].id_24 == id) {
            return &D_002201B0->recs_34[i];
        }
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int id, void *arg, Mat4 *m, int flags)
{
    ClassRec *rec = FindClass(id);

    if (rec == 0) {
        return 0;
    }
    return func_07F9D0(rec, arg, m, flags);
}

static __inline__ void SetPreset(State *s, Preset *p)
{
    s->preset_08.f_00 = p->f_00;
    s->preset_08.f_04 = p->f_04;
    s->preset_08.f_08 = p->f_08;
    s->preset_08.i_0C = p->i_0C;
    s->preset_08.i_10 = p->i_10;
    s->preset_08.f_14 = p->f_14;
    s->preset_08.f_18 = p->f_18;
    s->preset_08.f_1C = p->f_1C;
    s->preset_08.f_20 = p->f_20;
}

Obj *func_1754F8(Vec3 *pos, int unused, unsigned int mode, unsigned int time)
{
    Mat4 m;
    Obj *obj;
    State *s;
    Sound *snd;

    m.dir.x = D_00231740.dir.x;
    m.dir.y = D_00231740.dir.y;
    m.dir.z = D_00231740.dir.z;
    m.right.x = D_00231740.right.x;
    m.right.y = D_00231740.right.y;
    m.right.z = D_00231740.right.z;
    m.up.x = D_00231740.up.x;
    m.up.y = D_00231740.up.y;
    m.up.z = D_00231740.up.z;
    m.pos.x = pos->x;
    m.pos.y = pos->y;
    m.pos.z = pos->z;
    m.pos.w = 1.0f;
    m.right.w = 0.0f;
    m.up.w = 0.0f;
    m.dir.w = 0.0f;
    obj = Spawn(0xEA0FA0A2, 0, &m, 0xFF);
    if (obj != 0) {
        s = obj->state_58;
        s->f_24C = time;
        snd = func_000870(rand() % 3 + 3);
        if (snd != 0) {
            func_083E30(obj, snd, 0, 0, 0, 0, 0, 1, snd->f_14, snd->f_18, snd->f_1C, snd->f_20);
        }
        s->f_00 = 0.5f;
        s->f_04 = 0.35f;
        s->f_240 = 0.25f;
        s->f_244 = 0.25f;
        s->i_248 = 0x22;
        s->mode_250 = mode;
        switch (mode) {
        case 0:
            SetPreset(s, &D_00220F30);
            break;
        case 1:
            SetPreset(s, &D_00220F58);
            s->f_240 = 0.125f;
            s->f_00 = 0.1f;
            break;
        case 2:
            SetPreset(s, &D_00220F80);
            s->f_240 = 0.125f;
            s->f_00 = 0.1f;
            break;
        case 3:
            SetPreset(s, &D_00220FA8);
            s->f_240 = 0.125f;
            s->f_00 = 0.1f;
            break;
        }
        obj->b_45 = 0;
    }
    return obj;
}
