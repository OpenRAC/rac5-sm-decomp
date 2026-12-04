/* USA LEVEL_05.REL:0x15A7C0. Resolves the DreamMirror controller's scene
 * references and places its linked door using the mirror's basis.
 * Measured divpad at 1348 of 1388 bytes, with 304 differing words from +0x24.
 * Revisit local reference resolution and the two basis normalizations.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Actor Actor;
typedef struct Volume Volume;

typedef union {
    unsigned int offset;
    Actor *actor;
} ActorRef;

typedef union {
    unsigned int offset;
    Volume *volume;
} VolumeRef;

typedef struct {
    ActorRef mirror_00;
    ActorRef controller_04;
    unsigned int scene_offset_08;
    ActorRef door_0C;
    VolumeRef activation_10;
    ActorRef optional_14;
    ActorRef controlled_18[4];
} Params;

typedef struct {
    Actor *mirrors_00[7];
    unsigned int count_1C;
} MirrorState;

struct Actor {
    Vec4 right_00;
    Vec4 up_10;
    Vec4 forward_20;
    Vec4 pos_30;
    void *class_40;
    unsigned char index_44;
    unsigned char mode_45;
    unsigned char phase_46;
    char pad_47[0x0D];
    Params *params_54;
    MirrorState *state_58;
    char pad_5C[0x1A];
    unsigned char timer_76;
};

extern unsigned char *D_001F5E14;
extern float sqrtf(float);

static __inline__ int ResolveActor(ActorRef *ref)
{
    Actor *actor;

    if (ref->offset == 0) {
        return 0;
    }
    actor = (Actor *)(D_001F5E14 + ref->offset);
    if (actor->class_40 == 0) {
        ref->actor = 0;
        return 0;
    }
    ref->actor = actor;
    return 1;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Normalize(Vec4 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (!(length2 < 2.3841858e-7f)) {
        scale = 1.0f / sqrtf(length2);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

int func_15A7C0(Actor *object)
{
    Params *params = object->params_54;
    MirrorState *state = object->state_58;
    Actor *mirror;
    Actor *door;
    Vec4 direction;
    unsigned int i;

    if (!ResolveActor(&params->mirror_00)) {
        return 0;
    }
    if (!ResolveActor(&params->controller_04)) {
        return 0;
    }
    if (!ResolveActor(&params->door_0C)) {
        return 0;
    }
    if (params->scene_offset_08 == 0) {
        return 0;
    }
    params->scene_offset_08 = (unsigned int)(D_001F5E14 + params->scene_offset_08);
    if (params->activation_10.offset == 0) {
        return 0;
    }
    params->activation_10.volume = (Volume *)(D_001F5E14 + params->activation_10.offset);
    ResolveActor(&params->optional_14);
    ResolveActor(&params->controlled_18[0]);
    ResolveActor(&params->controlled_18[1]);
    ResolveActor(&params->controlled_18[2]);
    ResolveActor(&params->controlled_18[3]);

    mirror = params->mirror_00.actor;
    door = params->door_0C.actor;
    Copy(&door->forward_20, &mirror->forward_20);
    Copy(&door->right_00, &mirror->right_00);
    Copy(&door->up_10, &mirror->up_10);
    Copy(&door->pos_30, &mirror->pos_30);
    Normalize(&door->forward_20);
    Cross(&door->right_00, &door->up_10, &door->forward_20);
    Normalize(&door->right_00);
    Cross(&door->up_10, &door->forward_20, &door->right_00);
    direction.x = door->forward_20.x;
    direction.y = door->forward_20.y;
    direction.z = door->forward_20.z;
    door->forward_20.x = -door->forward_20.x;
    door->forward_20.y = -door->forward_20.y;
    door->forward_20.z = -door->forward_20.z;
    door->right_00.x = -door->right_00.x;
    door->right_00.y = -door->right_00.y;
    door->right_00.z = -door->right_00.z;
    door->pos_30.x = mirror->pos_30.x + direction.x * 10.3f;
    door->pos_30.y = mirror->pos_30.y + direction.y * 10.3f;
    door->pos_30.z = mirror->pos_30.z + direction.z * 10.3f;

    for (i = 0; i < 7; ++i) {
        state->mirrors_00[i] = 0;
    }
    state->count_1C = 0;
    object->timer_76 = 30;
    object->mode_45 = 0;
    object->phase_46 = 0;
    return 1;
}
