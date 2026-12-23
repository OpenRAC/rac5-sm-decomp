/* RAC5 role
 * Symbol: func_167970
 * Name: ObjectiveBeam_Draw
 * Kind: inferred
 * Subsystem: Multiplayer / Objective beam
 * Confidence: high
 * Behavior: Draws the objective beam and updates its visibility. It builds
 *   the box of the beam, and when the opacity is not zero sends the shared
 *   beam mesh to every enabled view with a material made of the axes of the
 *   actor, two texture coordinates and a white color with the current opacity.
 *   At the end it sets or clears flag 0x200 of the actor, depending on whether
 *   the box is in view. Returns nothing.
 * Evidence: The body stands between the ObjectiveBeam callbacks update and
 *   level_setup in the class table, and LEVEL_16:164450, the level_setup,
 *   fills the mesh record D_002E5668. func_1676E0 writes the box, func_06DE70
 *   tests it against the view planes and func_088E38 adds a mesh to the packet
 *   of a view. The flag name and the code that registers this body are not
 *   confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x167970; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x167970 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Frame {
    Vec3 right;
    Vec3 up;
    Vec3 front;
    Vec3 pos;
} Frame;

typedef struct Vec2 {
    float x, y;
} Vec2;

typedef struct Material {
    int flags;
    Frame *frame;
    Vec2 uvMin;
    Vec2 uvMax;
    unsigned int color;
} Material;

typedef struct Beam {
    float radius;
    float height;
    float alpha;
    unsigned int views;
    char pad_10[0xC];
    Vec2 uvMin;
    Vec2 uvMax;
} Beam;

typedef struct Actor {
    Vec3 right;
    float pad_0C;
    Vec3 front;
    float pad_1C;
    Vec3 up;
    float pad_2C;
    Vec3 pos;
    char pad_3C[0x1C];
    Beam *beam;
    char pad_5C[8];
    int flags;
} Actor;

typedef struct Mesh {
    int key;
    int data;
    int count;
} Mesh;

extern struct { unsigned int mask; } D_001A58C4;
extern int D_002544F0[2];
extern int D_002544F8[2];
extern int D_00254500[2];
extern Mesh D_002E5668;

extern void func_1676E0(Actor *actor, float *box);
extern int func_06DE70(float *box);
extern int func_088E38(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void ResetChannel(unsigned int i)
{
    D_002544F0[i] = 0;
    D_002544F8[i] = 0;
    D_00254500[i] = -1;
}

static __inline__ void DrawMesh(int data, int count, int key, int blend, int texture, const Material *material)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_001A58C4.mask & (1 << i)) {
            ResetChannel(i);
            func_088E38(data, count, key, blend, texture, material, i);
        }
    }
}

static __inline__ void SetFlag(int *flags, int mask, int on)
{
    if (!on)
        *flags &= ~mask;
    else
        *flags |= mask;
}

void func_167970(int view, Actor *actor)
{
    Beam *beam = actor->beam;
    float box[6];

    func_1676E0(actor, box);
    if (beam->alpha != 0.0f) {
        Frame frame;
        Material material;
        Material *m = &material;
        int key;
        int data;
        int count;
        unsigned int color;

        Copy(&frame.right, &actor->right);
        Copy(&frame.up, &actor->up);
        Copy(&frame.front, &actor->front);
        Copy(&frame.pos, &actor->pos);
        key = D_002E5668.key;
        data = D_002E5668.data;
        count = D_002E5668.count;
        D_001A58C4.mask = beam->views;
        color = ((int)(beam->alpha * 254.9f) << 24) | 0xFFFFFF;
        m->flags = 15;
        m->frame = &frame;
        material.uvMin = beam->uvMin;
        material.uvMax = beam->uvMax;
        material.color = color;
        DrawMesh(data, count, key, 0, 0, m);
    }
    SetFlag(&actor->flags, 0x200, func_06DE70(box));
}
