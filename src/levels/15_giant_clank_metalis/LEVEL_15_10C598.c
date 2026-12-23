/* RAC5 role
 * Symbol: func_10C598
 * Name: Ball_EnterFlight
 * Kind: inferred
 * Subsystem: Giant Clank / Cannon ball
 * Confidence: medium
 * Behavior: Entry of a flight state of a cannon ball. Sets the time to 0,
 *   stores the offset from its origin as start point, queues an animation
 *   blend of 0.095 per frame, sets the scale to 1 and takes the up and right
 *   vectors from the matrix built along the normalized flight direction, with
 *   the up axis of the identity matrix for a zero direction. Then it computes
 *   the path point of the start, places the attached mover there and starts
 *   sound 22 at the ball and sound 38 at the path point when the hero is
 *   within the range of each; sound 38 is kept as the flight sound.
 * Evidence: The record, the mover, the sound tables and sound 38 are the
 *   ones of the exact update LEVEL_15:10C9C0. That it is the entry function of
 *   a state is inferred from the time reset and from the table of enter and
 *   leave functions used there.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10C598, LEVEL_21.REL + 0x10C598; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10C598 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 axis[3];
} Matrix33;

typedef struct {
    int key;
    float progress;
    float step;
    char data[0x4C];
} Blend;

typedef struct {
    Blend entries[3];
    unsigned int first;
    unsigned int count;
} BlendQueue;

typedef struct Voice Voice;
typedef struct Setup Setup;

typedef struct {
    char pad_00[0x10];
    float range_10;
} Sound;

typedef struct {
    char pad_00[8];
    float value_08;
    float value_0C;
    float value_10;
    char pad_14[0x14];
    float value_28;
} SoundSetup;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Actor;

typedef struct {
    char pad_00[0x88];
    Vec3 pos_88;
    Vec3 target_94;
    int mode_A0;
} Mover;

typedef struct {
    char pad_00[8];
    int time_08;
    Vec3 start_0C;
    Vec3 up_18;
    Vec3 right_24;
    char pad_30[4];
    Voice *voice_34;
    char pad_38[0x0C];
    Vec3 dir_44;
    char pad_50[0x74];
    Vec3 pos_C4;
    char pad_D0[4];
    BlendQueue queue_D4;
    char pad_1E4[0x18];
    Vec3 origin_1FC;
    char pad_208[0x28];
    Setup *setup_230;
    char pad_234[0x74];
    float scale_2A8;
    char pad_2AC[0x8C];
    Mover mover_338;
} Ball;

extern Matrix33 D_002F3D68;
extern Actor D_00177D78;
extern Sound D_002F2FE0[];
extern SoundSetup D_0015D5C8[];
extern char D_002EFA20[];

extern float sqrtf(float x);
extern void func_0FD0E0(void *out, void *entry, float weight);
extern char *func_0FCE88(BlendQueue *queue, int key, float step);
extern void func_10B2B8(Matrix33 *out, Vec3 *dir);
extern void func_10B220(Vec3 *out, Vec3 *d, Setup *setup);
extern void func_11F3E8(Mover *m, char *table, Vec3 *pos);
extern void *func_12B2C0(int id, Sound *sound, Vec3 *pos, Voice **out, float f0, float f1, float f2, float f3);

static __inline__ Actor *Hero(void)
{
    return &D_00177D78;
}

static __inline__ const Matrix33 *Identity(void)
{
    return &D_002F3D68;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float DistSq3(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void SafeNormalize(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 2.384185791015625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float inverse = 1.0f / sqrtf(squared);

        out->x = inverse * v->x;
        out->y = inverse * v->y;
        out->z = inverse * v->z;
    }
}

static __inline__ void StartSound(int id, Vec3 *pos, Voice **voice)
{
    float d2 = DistSq3(&Hero()->pos_30, pos);
    Sound *sound = &D_002F2FE0[id];

    if (!(d2 > sound->range_10)) {
        SoundSetup *s = &D_0015D5C8[id];

        func_12B2C0(id, sound, pos, voice, s->value_0C, s->value_10, s->value_28, s->value_08);
    }
}

void func_10C598(Ball *b)
{
    Setup *setup = b->setup_230;
    Vec3 dir;
    Matrix33 m;
    Vec3 d;
    Vec3 p;

    b->time_08 = 0;
    Sub3(&b->start_0C, &b->pos_C4, &b->origin_1FC);
    func_0FCE88(&b->queue_D4, (int)func_0FD0E0, 0.0952380971f);
    b->scale_2A8 = 1.0f;
    SafeNormalize(&dir, &b->dir_44, &Identity()->axis[1]);
    func_10B2B8(&m, &dir);
    b->up_18 = m.axis[1];
    b->right_24 = m.axis[0];
    Sub3(&d, &b->pos_C4, &b->start_0C);
    func_10B220(&p, &d, setup);
    func_11F3E8(&b->mover_338, D_002EFA20, &p);
    StartSound(22, &b->pos_C4, 0);
    b->voice_34 = 0;
    StartSound(38, &p, &b->voice_34);
}
