/* RAC5 role
 * Symbol: func_06F860
 * Name: ApplyAnimationTracks
 * Kind: descriptive
 * Subsystem: Animation / Pose blending
 * Confidence: high
 * Behavior: Applies one animation to the shared pose of the current
 *   skeleton. Starting at a given track it evaluates every track whose bone
 *   hangs below the key bone, writes the result directly when the animation
 *   weight is negative, almost one or belongs to a kept root, and otherwise
 *   blends rotation, scale and translation by the weight. Bones that have no
 *   track in between, and those after the last track up to the given or last
 *   bone, are blended toward the default pose in the same way. Returns
 *   nothing.
 * Evidence: D_001858B0 is the shared array of 48-byte pose components and
 *   D_001870B4 the current skeleton, whose default pose and bone parents are
 *   read here. func_06E748 evaluates a track at the animation time,
 *   func_0E86F8 interpolates the rotations, and D_001870BC counts the
 *   evaluated tracks. The cursor record of the animation is moved to the front
 *   of its list and stamped with D_00148C38.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x06F860, LEVEL_21.REL + 0x06F860; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x06F860 */
typedef unsigned char u8;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    Quat rotation;
    Vec3 scale;
    float pad1C;
    Vec3 translation;
    float pad2C;
} Component;

typedef struct {
    char pad00[0x44];
    u8 parent;
    char pad45[0x0B];
} Bone;

typedef struct {
    int pad00;
    u8 count;
    char pad05[3];
    Bone *bones;
    Component *defaults;
} Skeleton;

typedef struct {
    int pad00;
    u8 bone;
    char pad05[0x0B];
} Track;

typedef struct {
    char pad00[0x0C];
    Track *tracks[8];
    char pad2C[3];
    u8 counts[1];
} Animation;

typedef struct {
    char bytes[0x70];
} Cursor;

typedef struct Node {
    struct Node *next;
    struct Node *previous;
} Node;

typedef struct {
    Node link;
    Cursor *cursors;
    void *owner;
    Node *list;
    unsigned int stamp;
} CursorPool;

typedef struct {
    Skeleton **skeletons;
    Animation *animation;
    float time;
    float weight;
    CursorPool *pool;
} Animator;

extern struct {
    int value;
} D_00148C38;
extern int D_0014AF0C;
extern Component D_001858B0[];
extern struct {
    Skeleton *skeleton;
} D_001870B4;
extern int D_001870BC;

extern int func_06D308(Animator *animator);
extern void func_06E748(Animation *animation, float time, Track *track, Cursor *cursor, Component *out, int bone, int looped);
extern void func_0708C8(Animator *animator);
extern void func_0E86F8(Quat *out, const Quat *a, const Quat *b, float t);

static __inline__ void Remove(Node *node)
{
    Node *next = node->next;
    Node *previous = node->previous;

    previous->next = next;
    next->previous = previous;
}

static __inline__ void InsertBefore(Node *node, Node *next)
{
    Node *previous = next->previous;

    node->next = next;
    node->previous = previous;
    previous->next = node;
    next->previous = node;
}

static __inline__ void MoveToFront(CursorPool *pool)
{
    Remove(&pool->link);
    InsertBefore(&pool->link, pool->list->next);
}

static __inline__ void BlendLinear(Component *out, const Component *to, float t)
{
    out->translation.x += (to->translation.x - out->translation.x) * t;
    out->translation.y += (to->translation.y - out->translation.y) * t;
    out->translation.z += (to->translation.z - out->translation.z) * t;
    out->scale.x += (to->scale.x - out->scale.x) * t;
    out->scale.y += (to->scale.y - out->scale.y) * t;
    out->scale.z += (to->scale.z - out->scale.z) * t;
}

static __inline__ void BlendDefault(int i, float weight, int keep)
{
    const Component *from = &D_001870B4.skeleton->defaults[i];
    Component *out = &D_001858B0[i];

    if (weight < 0.0f || (keep && i == 0)) {
        *out = *from;
    } else {
        BlendLinear(out, from, weight);
        func_0E86F8(&out->rotation, &out->rotation, &from->rotation, weight);
    }
}

static __inline__ void BlendDefaults(int first, int last, float weight, int keep)
{
    int i;

    for (i = first; i <= last; i++)
        BlendDefault(i, weight, keep);
}

void func_06F860(Animator *animator, u8 key, u8 start, u8 last, int keep)
{
    Bone *bones;
    int looped;
    int previous;
    int index;
    Track *track;
    Cursor *cursor;
    CursorPool *pool;

    if (animator->pool == 0)
        func_0708C8(animator);
    previous = key - 1;
    looped = func_06D308(animator);
    D_001870B4.skeleton = animator->skeletons[D_0014AF0C];
    bones = animator->skeletons[D_0014AF0C]->bones;
    index = start;
    track = &animator->animation->tracks[D_0014AF0C][start];
    pool = animator->pool;
    MoveToFront(pool);
    pool->stamp = D_00148C38.value;
    cursor = pool->cursors;
    while (index < animator->animation->counts[D_0014AF0C]) {
        Component *out = &D_001858B0[track->bone];
        Bone *bone = &bones[track->bone];

        if (index != start && bone->parent < key)
            break;
        if (animator->weight < 0.0f || animator->weight >= 0.99f || (track->bone == 0 && keep)) {
            func_06E748(animator->animation, animator->time, track, cursor, out, track->bone, looped);
        } else {
            float weight = animator->weight;
            Animation *animation = animator->animation;
            Component pose;

            func_06E748(animation, animator->time, track, cursor, &pose, track->bone, looped);
            func_0E86F8(&out->rotation, &out->rotation, &pose.rotation, weight);
            BlendLinear(out, &pose, weight);
        }
        if (previous != track->bone - 1)
            BlendDefaults(previous + 1, track->bone - 1, animator->weight, keep);
        previous = track->bone;
        D_001870BC++;
        cursor++;
        index++;
        track++;
    }
    if (key == 0)
        last = D_001870B4.skeleton->count - 1;
    if (previous < last)
        BlendDefaults(previous + 1, last, animator->weight, keep);
}
