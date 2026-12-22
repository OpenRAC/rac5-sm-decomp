/* RAC5 role
 * Symbol: func_19C540
 * Name: SinkAndRescaleActor
 * Kind: inferred
 * Subsystem: Level objects / Transforms
 * Confidence: medium
 * Behavior: Takes a copy of an actor's world matrix, lowers its position by
 *   10000 units on Y, scales its three axis rows by the constant vector
 *   D_00239740 and writes the result back. Recomputes the inverse matrix that
 *   follows it, sets the byte D_0021D081, clears a state byte of the owner,
 *   stops the sound held by the second argument and stores the given value in
 *   the owner at +0x34.
 * Evidence: func_1275D8 is the 4x4 matrix inverse and func_082CA0 stops a
 *   positional sound and clears its handle. Moving the actor far below the
 *   level suggests that it is being hidden; the meaning of the flag and of the
 *   stored value is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19C540; one complete USA placement
 */

/* LEVEL_07.REL:0x19C540 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Mat4 {
    float m[16];
} Mat4;

typedef struct Pose {
    int w00;
    Mat4 world;
    Mat4 inverse;
} Pose;

typedef struct Actor {
    char pad_00[0x28];
    Pose *pose;
} Actor;

typedef struct Owner {
    char pad_00[0x34];
    float f34;
    char pad_38[0x3E];
    unsigned char b76;
} Owner;

typedef struct Info {
    char pad_00[0x18];
    char *sound;
} Info;

extern Vec3 D_00239740;
extern unsigned char D_0021D081;

extern int func_1275D8(float *dst, float *m);
extern void func_082CA0(char *record);

static __inline__ void CopyMat(float *d, float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

static __inline__ void ScaleRow(float *d, float *s, float k)
{
    d[0] = k * s[0];
    d[1] = k * s[1];
    d[2] = k * s[2];
}

static __inline__ void Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __inline__ void ScaleMat(Mat4 *d, Mat4 *s, Vec3 *k)
{
    ScaleRow(d->m, s->m, k->x);
    ScaleRow(d->m + 4, s->m + 4, k->y);
    ScaleRow(d->m + 8, s->m + 8, k->z);
    Copy4(d->m + 12, s->m + 12);
}

void func_19C540(Owner *o, Info *info, Actor *actor, float *value)
{
    Mat4 m;
    Vec3 scale;
    Pose *pose = actor->pose;
    Mat4 *w = &pose->world;

    CopyMat(m.m, w->m);
    m.m[13] = m.m[13] - 10000.0f;
    scale = D_00239740;
    ScaleMat(w, &m, &scale);
    func_1275D8(pose->inverse.m, w->m);
    D_0021D081 = 1;
    o->b76 = 0;
    func_082CA0(info->sound);
    o->f34 = *value;
}
