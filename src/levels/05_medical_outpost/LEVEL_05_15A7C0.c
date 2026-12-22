/* RAC5 role
 * Symbol: func_15A7C0
 * Name: DreamMirror::activate
 * Kind: inferred
 * Subsystem: Gameplay / Dream mirrors
 * Confidence: high
 * Behavior: Activates a mirror object. It turns the scene offsets of the
 *   mirror, its controller, the linked door, a scene record and an activation
 *   volume into pointers and fails when a required one is missing; five more
 *   references are optional. It then copies the mirror's matrix to the door,
 *   makes the axes unit length and perpendicular, turns the door to face the
 *   other way and moves it 10.3 units along the mirror's forward axis. Last it
 *   clears the list of seven reflected objects and sets the draw distance and
 *   the start state.
 * Evidence: The function is installed as the activate callback of the class
 *   named DreamMirror. References are offsets from the scene base at
 *   D_001F5E14, and an object reference counts as missing when its class
 *   pointer is null. The purpose of the five optional references is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x15A7C0; one complete USA placement
 */

/* LEVEL_05.REL:0x15A7C0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Mat4;

typedef struct Actor Actor;

typedef struct {
    Actor *mirror_00;
    Actor *controller_04;
    char *scene_08;
    Actor *door_0C;
    char *activation_10;
    Actor *optional_14;
    Actor *controlled_18[4];
} Settings;

typedef struct {
    Actor *reflected_00[7];
    int count_1C;
} State;

struct Actor {
    Mat4 matrix_00;
    void *class_40;
    unsigned char index_44;
    unsigned char mode_45;
    unsigned char phase_46;
    char pad_47[0x54 - 0x47];
    Settings *settings_54;
    State *state_58;
    char pad_5C[0x76 - 0x5C];
    unsigned char timer_76;
};

extern char *D_001F5E14;

extern float sqrtf(float x);

static __inline__ int ResolveActor(Actor **link)
{
    int offset;
    Actor *actor;

    offset = (int)*link;
    if (offset == 0) {
        return 0;
    }
    actor = (Actor *)(D_001F5E14 + offset);
    if (actor->class_40 == 0) {
        *link = 0;
        return 0;
    }
    *link = actor;
    return 1;
}

static __inline__ int ResolveData(char **link)
{
    if (*link == 0) {
        return 0;
    }
    *link = D_001F5E14 + (int)*link;
    return 1;
}

static __inline__ void CopyMat(Mat4 *d, Mat4 *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

static __inline__ void Normalize(Vec4 *v)
{
    float len;
    float inv;

    len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(len < 2.384185791015625e-07f)) {
        inv = 1.0f / sqrtf(len);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void Cross(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Negate(Vec4 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void Copy3(Vec3 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaled(Vec4 *d, Vec4 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

int func_15A7C0(Actor *object)
{
    Settings *settings;
    State *state;
    Actor *mirror;
    Actor *door;
    Vec3 direction;
    unsigned int i;

    settings = object->settings_54;
    state = object->state_58;
    if (!ResolveActor(&settings->mirror_00)) {
        return 0;
    }
    if (!ResolveActor(&settings->controller_04)) {
        return 0;
    }
    if (!ResolveActor(&settings->door_0C)) {
        return 0;
    }
    if (!ResolveData(&settings->scene_08)) {
        return 0;
    }
    if (!ResolveData(&settings->activation_10)) {
        return 0;
    }
    ResolveActor(&settings->optional_14);
    ResolveActor(&settings->controlled_18[0]);
    ResolveActor(&settings->controlled_18[1]);
    ResolveActor(&settings->controlled_18[2]);
    ResolveActor(&settings->controlled_18[3]);
    mirror = settings->mirror_00;
    door = settings->door_0C;
    CopyMat(&door->matrix_00, &mirror->matrix_00);
    Normalize(&door->matrix_00.forward);
    Cross(&door->matrix_00.right, &door->matrix_00.up, &door->matrix_00.forward);
    door->matrix_00.right.w = 0.0f;
    Normalize(&door->matrix_00.right);
    Cross(&door->matrix_00.up, &door->matrix_00.forward, &door->matrix_00.right);
    door->matrix_00.up.w = 0.0f;
    Copy3(&direction, &door->matrix_00.forward);
    Negate(&door->matrix_00.forward);
    Negate(&door->matrix_00.right);
    AddScaled(&door->matrix_00.pos, &mirror->matrix_00.pos, &direction, 10.3f);
    for (i = 0; i < 7; i++) {
        state->reflected_00[i] = 0;
    }
    state->count_1C = 0;
    object->timer_76 = 30;
    object->phase_46 = 0;
    object->mode_45 = 0;
    return 1;
}
