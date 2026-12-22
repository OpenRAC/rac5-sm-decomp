/* RAC5 role
 * Symbol: func_19AF20
 * Name: SetPathObjectState
 * Kind: descriptive
 * Subsystem: Moving objects / State
 * Confidence: medium
 * Behavior: Stores the new state byte of a path-following object. State 0
 *   first copies the starting path point to the position, sets the next and
 *   previous point indices with wrap-around, derives the step from the seconds
 *   of that point, rebuilds the scaled world matrix and its inverse and clears
 *   the timer. State 3 raises a finished flag, clears the counters, resets a
 *   handle to all ones and sets bit 0x40 of the flags.
 * Evidence: func_11A8C0 is the 4x4 matrix inverse, and the path keys hold x,
 *   y, z and a pointer to a seconds value. The meaning of the other states and
 *   of the handle is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x19AF20; one complete USA placement
 */

/* LEVEL_06.REL:0x19AF20 */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Key {
    float x;
    float y;
    float z;
    float *seconds;
} Key;

typedef struct Path {
    char pad_00[4];
    Key *keys;
    char pad_08[0xC];
    u16 count;
} Path;

typedef struct Mats {
    int pad_00;
    Vec4 world[4];
    Vec4 inverse[4];
} Mats;

typedef struct Track {
    Path *path;
    Mats *mats;
    float step;
    char pad_0C[0x14];
    float scale[3];
    u8 next;
    u8 prev;
    u8 start;
    char pad_2F;
    int count_30;
    char pad_34[9];
    u8 flag_3D;
} Track;

typedef struct Obj {
    Vec4 rows[3];
    Vec4 pos;
    char pad_40[5];
    u8 state;
    u8 flag_46;
    char pad_47[0xD];
    Track *track;
    char pad_58[0xC];
    int flags;
    unsigned int handle;
    char pad_6C[4];
    int time;
} Obj;

extern int func_11A8C0(float *dst, float *m);

static __inline__ void ScaleRow(Vec4 *dst, Vec4 *src, float s)
{
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

static __inline__ void CopyRow(Vec4 *dst, Vec4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

static __inline__ void BuildScaledMatrix(Vec4 *dst, Vec4 *rows, Vec4 *pos, float *scale)
{
    ScaleRow(&dst[0], &rows[0], scale[0]);
    ScaleRow(&dst[1], &rows[1], scale[1]);
    ScaleRow(&dst[2], &rows[2], scale[2]);
    CopyRow(&dst[3], pos);
}

void func_19AF20(Obj *o, int newState)
{
    unsigned int state = newState & 0xFF;
    Track *track = o->track;

    switch (state) {
    case 0: {
        Path *path = track->path;
        Key *key = &path->keys[track->start];
        Vec4 *pos = &o->pos;
        Mats *mats;
        float seconds;

        pos->x = key->x;
        pos->y = key->y;
        pos->z = key->z;
        track->next = track->start + 1;
        if (track->next >= path->count)
            track->next = 0;
        track->prev = track->start;
        seconds = 1.0f;
        if (key->seconds != 0)
            seconds = *key->seconds;
        track->step = 0.033333335f / seconds;
        mats = track->mats;
        BuildScaledMatrix(mats->world, o->rows, pos, track->scale);
        func_11A8C0(&mats->inverse[0].x, &mats->world[0].x);
        o->time = 0;
        break;
    }
    case 3:
        o->flag_46 = 1;
        track->count_30 = 0;
        o->handle = 0xFFFFFFFF;
        o->flags |= 0x40;
        track->flag_3D = 0;
        break;
    }
    o->state = state;
}
