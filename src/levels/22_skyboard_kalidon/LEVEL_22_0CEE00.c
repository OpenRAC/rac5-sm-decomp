/* RAC5 role
 * Symbol: func_0CEE00
 * Name: SpawnFadingBeam
 * Kind: descriptive
 * Subsystem: Effects / Beams
 * Confidence: medium
 * Behavior: Creates a beam effect between two points and returns its record,
 *   or 0 when no record is free. It stores the width and one colour for each
 *   end, a drift vector and the life in frames, and counts the new effect. For
 *   each end with its fade flag set, the alpha byte of the colour becomes the
 *   start value of a fade and the step per frame is computed: over half of the
 *   life for the first end and over the whole life for the second.
 * Evidence: func_084880 or func_084998 allocates the record with the texture
 *   of D_001ED980 for the given kind, func_0CF050 is stored as the update
 *   callback and D_00165C3C is incremented. Callers of the allocation helpers
 *   name their result a beam or particle; the meaning of the flag argument is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0CEE00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0CEE00 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned int color;
    Vec3 pos;
    float width;
} End;

typedef struct {
    Vec3 drift;
    short life;
    char pad0E[2];
    float fadeStep[2];
    float fade[2];
    char pad20[0xC];
    unsigned int colorA;
    char pad30[0xC];
    unsigned int colorB;
} Motion;

typedef struct Beam {
    void (*update)(struct Beam *beam);
    char pad04[4];
    End end[2];
    Motion motion;
} Beam;

typedef struct {
    unsigned short texture;
    unsigned short pad;
} Kind;

typedef struct {
    int created;
} Counters;

extern Kind D_001ED980[];
extern Counters D_00165C3C;

extern Beam *func_084880(int group, int count, unsigned int texture, int kind, int flag);
extern Beam *func_084998(int group, int count, unsigned int texture, int kind, int flag);
extern void func_0CF050(Beam *beam);

Beam *func_0CEE00(unsigned char group, const Vec3 *from, const Vec3 *to, const Vec3 *drift, unsigned int colorA,
                  unsigned int colorB, unsigned char fadeA, unsigned char fadeB, float width, float life, int count,
                  int kind, unsigned char flag, unsigned char first)
{
    Beam *beam;
    Motion *motion;
    int frames;
    float fade;

    if (first)
        beam = func_084880(group, count, D_001ED980[kind].texture, 0, flag != 0);
    else
        beam = func_084998(group, count, D_001ED980[kind].texture, 0, flag != 0);
    if (beam == 0)
        return 0;
    beam->update = func_0CF050;
    beam->end[0].color = colorA;
    beam->end[1].color = colorB;
    frames = (int)life;
    motion = &beam->motion;
    beam->end[0].pos.x = from->x;
    beam->end[0].pos.y = from->y;
    beam->end[0].pos.z = from->z;
    beam->end[1].pos.x = to->x;
    beam->end[1].pos.y = to->y;
    beam->end[1].pos.z = to->z;
    beam->end[0].width = width;
    beam->end[1].width = width;
    D_00165C3C.created++;
    motion->drift.x = drift->x;
    motion->drift.y = drift->y;
    motion->drift.z = drift->z;
    motion->life = frames;
    if (fadeA) {
        fade = (float)(colorA >> 24);
        motion->fade[0] = fade;
        motion->colorA = colorA & 0xFFFFFF;
        motion->fadeStep[0] = fade / (life * 0.5f);
    } else {
        motion->fadeStep[0] = 0.0f;
    }
    if (fadeB) {
        fade = (float)(colorB >> 24);
        motion->fade[1] = fade;
        motion->colorB = colorB & 0xFFFFFF;
        motion->fadeStep[1] = fade / life;
    } else {
        motion->fadeStep[1] = 0.0f;
    }
    return beam;
}
