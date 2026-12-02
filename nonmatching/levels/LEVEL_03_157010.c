/*
 * USA LEVEL_03.REL 157010 with GCC -O2 -G0. The isolated representative link
 * is 992/996 bytes with 139 word differences, first at +0x4. Recover
 * scheduling of the early return and shared tail so the two positional sound
 * imports reach retail offsets +0x37C and +0x3AC.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float unused;
} Point;

typedef struct {
    unsigned char pad00[4];
    Point *points;
} Path;

typedef struct {
    unsigned char pad00[4];
    float speed;
} Drive;

typedef struct {
    unsigned char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} SoundPreset;

typedef struct Voice Voice;
typedef struct GDE_Sound GDE_Sound;
typedef struct Object Object;

typedef struct {
    Path *path;
    Object *drive;
    void *activation_region;
    void *audible_region;
    unsigned char pad10[4];
    float speed;
    float pause_duration;
    float travel_duration;
    Object *pieces[12];
    void (*activate[12])(Object *);
    unsigned char rotation_step;
    unsigned char pad81[3];
    Voice *voice;
    unsigned char active[12];
    unsigned char point_index[12];
    void *blocked_region;
    unsigned char piece_count;
    unsigned char placement_count;
    unsigned char first_point;
} Parameters;

struct Object {
    unsigned char pad00[0x30];
    Vec3 pos;
    unsigned char pad3C[9];
    unsigned char mode;
    unsigned char pad46[0x0E];
    void *parameters;
    unsigned char pad58[4];
    unsigned int id;
    unsigned char pad60[4];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
    unsigned char pad74[4];
    unsigned char rotation;
};

extern SoundPreset *D_0021FB04;
extern SoundPreset *D_0021FB08;
extern GDE_Sound *D_0021FB0C;
extern unsigned int D_0020C638;
extern Object D_0024FFC0;
extern const Vec3 D_00237890;
extern const Vec3 D_002378A0;
extern Voice *D_003AE828;
extern Voice *D_003AE82C;

extern void func_01A0B0(float *position);
extern int func_084588(void *region, void *position);
extern void func_080918(char *voice);
extern void func_0807B0(Object *object, int sound, Voice **handle, int loop, int c4,
                       int b1, unsigned char priority, int b0,
                       float f0, float f1, float f2, float f3);
extern void func_157968(Object *object);
extern void func_1573F8(Object *object, float step);
extern int SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
    GDE_Sound *sound, const Vec3 *position, float gain, Voice **handle, unsigned int tick);

void func_157010(Object *object, float step)
{
    Parameters *p = object->parameters;
    SoundPreset *preset;
    Object *piece;
    Point *point;
    float position[4];
    unsigned int i;

    func_01A0B0(position);
    if (!func_084588(p->audible_region, position)) {
        if (p->voice) {
            func_080918((char *)p->voice);
            p->voice = 0;
        }
        if (object->id == 0x5C2D7F1C) {
            if (D_003AE828) {
                func_080918((char *)D_003AE828);
                D_003AE828 = 0;
            }
            if (D_003AE82C) {
                func_080918((char *)D_003AE82C);
                D_003AE82C = 0;
            }
        }
        return;
    }

    if (!p->voice) {
        preset = D_0021FB04;
        if (preset)
            func_0807B0(object, (int)preset, &p->voice, 0, 0, 0, 0, 1,
                        preset->f14, preset->f18, preset->f1C, preset->f20);
    }
    if (object->mode == 0) {
        for (i = 0; i < p->placement_count && (piece = p->pieces[i]) != 0; ++i) {
            if (p->path) {
                point = &p->path->points[i + p->first_point];
                piece->pos.x = point->position.x;
                piece->pos.y = point->position.y;
                piece->pos.z = point->position.z;
                p->active[i] = 2;
                piece->flags &= ~0x20U;
                p->point_index[i] = p->first_point + i;
            }
        }
        object->mode = p->activation_region ? 1 : 2;
    }

    if (object->mode == 1) {
        if (p->activation_region && func_084588(p->activation_region, position)) {
            for (i = 0; i < p->piece_count; ++i) {
                if (p->active[i] && p->activate[i])
                    p->activate[i](p->pieces[i]);
            }
        }
    } else if (object->mode == 2) {
        if (p->blocked_region && func_084588(p->blocked_region, &D_0024FFC0.pos))
            return;
        object->timer += p->speed * step;
        if (p->travel_duration <= object->timer) {
            func_157968(object);
            object->timer = 0.0f;
            object->mode = 3;
        }
        object->rotation += p->rotation_step;
        if (p->drive)
            ((Drive *)p->drive->parameters)->speed = p->speed;
    } else {
        object->timer += step;
        if (p->pause_duration <= object->timer) {
            object->mode = 2;
            object->timer = 0.0f;
            preset = D_0021FB08;
            if (preset)
                func_0807B0(object, (int)preset, 0, 0, 0, 0, 0, 1,
                            preset->f14, preset->f18, preset->f1C, preset->f20);
        }
        if (p->drive)
            ((Drive *)p->drive->parameters)->speed = 0.0f;
    }

    if (object->id == 0x5C2D7F1C) {
        if (!D_003AE828)
            SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
                D_0021FB0C, &D_00237890, 0.0f, &D_003AE828, D_0020C638);
        if (!D_003AE82C)
            SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
                D_0021FB0C, &D_002378A0, 0.0f, &D_003AE82C, D_0020C638);
    }
    func_1573F8(object, step);
}
