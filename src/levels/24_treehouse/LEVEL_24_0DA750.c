/* RAC5 role
 * Symbol: func_0DA750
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
 * Evidence: func_08C8B0 or func_08C9C8 allocates the record with the texture
 *   of D_00263C80 for the given kind, func_0DA9A0 is stored as the update
 *   callback and D_001D753C is incremented. Callers of the allocation helpers
 *   name their result a beam or particle; the meaning of the flag argument is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0DA750; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0DA750 */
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

extern Kind D_00263C80[];
extern Counters D_001D753C;

extern Beam *func_08C8B0(int group, int count, unsigned int texture, int kind, int flag);
extern Beam *func_08C9C8(int group, int count, unsigned int texture, int kind, int flag);
extern void func_0DA9A0(Beam *beam);

Beam *func_0DA750(unsigned char group, const Vec3 *from, const Vec3 *to, const Vec3 *drift, unsigned int colorA,
                  unsigned int colorB, unsigned char fadeA, unsigned char fadeB, float width, float life, int count,
                  int kind, unsigned char flag, unsigned char first)
{
    Beam *beam;
    Motion *motion;
    int frames;
    float fade;

    if (first)
        beam = func_08C8B0(group, count, D_00263C80[kind].texture, 0, flag != 0);
    else
        beam = func_08C9C8(group, count, D_00263C80[kind].texture, 0, flag != 0);
    if (beam == 0)
        return 0;
    beam->update = func_0DA9A0;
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
    D_001D753C.created++;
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
