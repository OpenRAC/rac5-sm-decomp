/* RAC5 role
 * Symbol: func_17EA30
 * Name: UpdateMapCutscene
 * Kind: descriptive
 * Subsystem: Cutscenes / Map
 * Confidence: high
 * Behavior: Runs one frame of the map cutscene by the state in the byte at
 *   0x45. State 0 waits for a trigger, stops the player, plays a sound and
 *   takes the current camera matrix. State 1 moves the camera along a smooth
 *   curve to a fixed point, turned toward the map, then shows the broken
 *   sections, hides the whole map and gives every piece a random start speed.
 *   State 2 makes the parts fall, starts an effect once and after six seconds
 *   gives the camera back and turns the player toward the old camera point.
 *   State 3 sets a record flag when a counter reaches three. While the scene
 *   is active it also draws a red glow whose size grows, holds and shrinks.
 * Evidence: The class table names this slot Lvl06MapCutscene::update and the
 *   references are those that its activate method at 0x17E720 fills.
 *   func_17F868 and func_17FB18 pick the start speeds, func_17FA88 moves a
 *   falling part, func_001088 installs func_001370 or func_003008 as the
 *   camera update, and func_085960 draws the glow. The counter behind
 *   D_001E2EAC and the record 0x31 passed to func_025930 are not identified.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x17FEE8
 */

/* LEVEL_06.REL:0x17FEE8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct Part {
    Matrix matrix;
    char pad40[0x61 - 0x40];
    unsigned char show_flags;
    char pad62[2];
    unsigned int flags;
} Part;

typedef struct Refs {
    Part *base;
    Part *sections[3];
    Part *pieces[6];
    Part *extras[3];
    Part *linked_34;
    Vec3 start_forward;
    Vec3 start_pos;
    Part *linked_50;
    Part *linked_54;
    float pulse;
    unsigned char pulse_state;
    char pad5D[3];
    Vec3 section_speeds[3];
    Vec3 piece_speeds[9];
    Vec3 section_axes[3];
    Vec3 piece_axes[9];
} Refs;

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Cutscene {
    Matrix matrix;
    char pad40[5];
    unsigned char active;
    unsigned char step;
    char pad47[0xD];
    Refs *refs;
    char pad58[0x18];
    float timer;
} Cutscene;

typedef struct Player {
    Matrix matrix;
    char pad40[0x1C0];
    Vec3 heading;
} Player;

extern char *D_001E2EAC;
extern Sound *D_001F773C;
extern Sound *D_001F7740;
extern const Matrix D_00206C40;
extern const Vec4 D_00206D08;
extern const Vec3 D_00211928;
extern Player D_00221EC0;

extern float sqrtf(float x);
extern void func_001000(int slot);
extern void func_001088(int slot, void *update, Cutscene *camera);
extern Matrix *func_0011D8(void);
extern void *func_001370(float *horizontal, float *vertical, int slot, Cutscene *camera);
extern void func_0018A0(int slot);
extern void func_002C50(int slot);
extern void *func_003008(float *horizontal, float *vertical, int slot, int player);
extern void func_018B30(Vec4 *position);
extern void func_025930(int index, int set, int clear);
extern int func_067940(Player *player);
extern void func_067800(Player *player, int flag);
extern void func_07A5B0(Cutscene *owner, Sound *sound, void **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern void func_07CE78(Part *part);
extern void func_07D740(Part *part);
extern void func_080C60(unsigned int value);
extern void func_085960(const Vec3 *position, unsigned int color, float size);
extern void func_0D6A20(float scale, float amount, float time, int kind, const Vec3 *position, unsigned int color, int mode, int index, int mask, unsigned int flags);
extern void func_0E89F0(unsigned int index, Vec4 *position);
extern void func_17F868(Cutscene *cutscene, Vec3 *speed, Vec3 *axis);
extern void func_17FA88(Part *part, Vec3 *speed, Vec3 *axis, float angle);
extern void func_17FB18(Cutscene *cutscene, Vec3 *speed, Vec3 *axis);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

/* Gives the horizontal part of a vector the wanted length. */
static inline void SetFlatLength(Vec4 *v, float length)
{
    float k = v->x * v->x + v->z * v->z;

    if (!(k < 2.3841858e-7f)) {
        k = length / Sqrt(k);
        v->x = k * v->x;
        v->z = k * v->z;
    }
}

static inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static inline void Copy(Vec3 *o, const Vec4 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static inline void Sub(Vec4 *o, const Vec4 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (!(square < 2.3841858e-7f)) {
        k = 1.0f / Sqrt(square);
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static inline void Cross(Vec4 *o, const Vec4 *a, const Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline float Smooth(const float *a, const float *b, float t)
{
    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

static inline void SmoothVector(Vec4 *o, const Vec3 *a, const Vec3 *b, float t)
{
    o->x = Smooth(&a->x, &b->x, t);
    o->y = Smooth(&a->y, &b->y, t);
    o->z = Smooth(&a->z, &b->z, t);
}

static inline void SetAxes(Matrix *m, const Vec4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static inline void PlaySound(Cutscene *owner, Sound *sound)
{
    if (sound != 0)
        func_07A5B0(owner, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void Show(Part *part)
{
    part->show_flags |= 1;
}

static inline void Hide(Part *part)
{
    part->show_flags &= ~1;
}

void func_17EA30(Cutscene *o)
{
    Refs *refs = o->refs;
    Vec4 vector; /* a scratch vector, also the point where the map glows */

    if (o->active == 0) {
        if (o->step == 0) {
            if (!(refs->linked_50->flags & 6))
                return;
            o->step = 1;
        }
        func_018B30(&vector);
        if (!(refs->linked_34->flags & 1)) {
            unsigned int i;

            if (func_067940(&D_00221EC0))
                func_067800(&D_00221EC0, 0);
            PlaySound(o, D_001F773C);
            CopyMatrix(&o->matrix, func_0011D8() ? func_0011D8() : &D_00206C40);
            Copy(&refs->start_pos, &o->matrix.pos);
            Copy(&refs->start_forward, &o->matrix.forward);
            o->active = 1;
            func_001088(0, func_001370, o);
            func_080C60(0);
            func_07D740(refs->base);
            func_07D740(refs->sections[0]);
            func_07D740(refs->sections[1]);
            func_07D740(refs->sections[2]);
            for (i = 0; i < 6; i++) {
                func_07D740(refs->pieces[i]);
                if (i < 3)
                    func_07CE78(refs->extras[i]);
            }
            o->timer = 0.0f;
        }
    } else if (o->active == 1) {
        o->timer += (0.00952381f * STEP);
        if (o->timer > 1.0f) {
            unsigned int i;

            o->timer = 0.0f;
            o->active = 2;
            Show(refs->sections[0]);
            Show(refs->sections[1]);
            Show(refs->sections[2]);
            Hide(refs->base);
            func_07D740(refs->base);
            func_0D6A20(5.0f, 0.0f, 0.5f, 0, 0, 0xFFFFFFFF, 0, 7, 0, 0xFFFFFFFF);
            func_17F868(o, &refs->section_speeds[0], &refs->section_axes[0]);
            func_17F868(o, &refs->section_speeds[1], &refs->section_axes[1]);
            func_17F868(o, &refs->section_speeds[2], &refs->section_axes[2]);
            for (i = 0; i < 9; i++)
                func_17FB18(o, &refs->piece_speeds[i], &refs->piece_axes[i]);
            o->step = 0;
            return;
        } else {
            SmoothVector(&o->matrix.pos, &refs->start_pos, &D_00211928, o->timer);
            Sub(&vector, &refs->base->matrix.pos, &D_00211928);
            Normalize(&vector);
            SmoothVector(&o->matrix.forward, &refs->start_forward, (Vec3 *)&vector, o->timer);
            Normalize(&o->matrix.forward);
            SetAxes(&o->matrix, &D_00206D08);
        }
    } else if (o->active == 2) {
        o->timer += (1.0f / 25.0f);
        if (o->timer >= 0.5f && o->step == 0) {
            Matrix place;

            PlaySound(o, D_001F7740);
            CopyMatrix(&place, &refs->base->matrix);
            place.pos.x += 3.0f;
            func_0E89F0(13, &place.pos);
            o->step = 1;
        }
        if (o->timer >= 1.0f) {
            unsigned int i;

            func_17FA88(refs->sections[0], &refs->section_speeds[0], &refs->section_axes[0], 0.1f);
            func_17FA88(refs->sections[1], &refs->section_speeds[1], &refs->section_axes[1], 0.1f);
            func_17FA88(refs->sections[2], &refs->section_speeds[2], &refs->section_axes[2], 0.1f);
            for (i = 0; i < 9; i++)
                func_17FA88(i < 6 ? refs->pieces[i] : refs->extras[i - 6], &refs->piece_speeds[i], &refs->piece_axes[i], 0.3f);
        }
        if (o->timer >= 6.0f) {
            Player *player;
            unsigned int i;

            func_001088(0, func_003008, 0);
            func_080C60(2);
            o->active = 3;
            player = &D_00221EC0;
            vector.x = o->matrix.pos.x - player->matrix.pos.x;
            vector.z = o->matrix.pos.z - player->matrix.pos.z;
            SetFlatLength(&vector, 1.0f);
            vector.y = 0.0f;
            Copy(&player->heading, &vector);
            Copy((Vec3 *)&player->matrix.forward, &vector);
            for (i = 0; i < 2; i++)
                func_002C50(i);
            func_0018A0(0);
            func_001000(0);
        }
    } else if (o->active == 3) {
        if ((unsigned char)(D_001E2EAC + 0x10000)[0x512] >= 3) {
            func_025930(0x31, 1, 0xFF);
            refs->pulse_state = 3;
        }
    }
    if (o->active != 0) {
        Copy((Vec3 *)&vector, &o->matrix.pos);
        if (refs->pulse_state == 0) {
            refs->pulse += 0.033333335f;
            if (refs->pulse > 1.0f) {
                refs->pulse = 0.0f;
                refs->pulse_state = 1;
                func_085960((Vec3 *)&vector, 0xFF0000FF, 30.0f);
            } else {
                func_085960((Vec3 *)&vector, 0xFF0000FF, refs->pulse * 30.0f);
            }
        } else if (refs->pulse_state == 1) {
            refs->pulse += (1.0f / 25.0f);
            if (refs->pulse >= 0.2f) {
                refs->pulse_state = 2;
                refs->pulse = 1.0f;
            }
            func_085960((Vec3 *)&vector, 0xFF0000FF, 30.0f);
        } else if (refs->pulse_state == 2) {
            refs->pulse -= 0.033333335f;
            if (refs->pulse < 0.0f) {
                refs->pulse_state = 0;
                refs->pulse = 0.0f;
                func_085960((Vec3 *)&vector, 0xFF0000FF, 1.0f);
            } else {
                func_085960((Vec3 *)&vector, 0xFF0000FF, refs->pulse * 30.0f);
            }
        }
    }
}
