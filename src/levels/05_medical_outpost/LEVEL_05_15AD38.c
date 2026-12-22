/* RAC5 role
 * Symbol: func_15AD38
 * Name: UpdateDreamMirror
 * Kind: descriptive
 * Subsystem: Medical Outpost / Dream mirror
 * Confidence: medium
 * Behavior: Update of the controller of the dream mirrors. It first waits
 *   until the player is inside its volume, then clears a flag on the door
 *   object and starts up to four linked objects. When the door reaches its
 *   state 0x10 it creates either seven mirror parts from a table or a single
 *   one. Later it waits until the first part has finished, switches the door
 *   object, and when no part is active any more it stops the linked objects.
 *   In every call it takes the direction from itself to the view position and,
 *   by comparing it with its own axes, switches a state of the main mirror
 *   object on or off.
 * Evidence: The class callback table names DreamMirror::update. func_082088
 *   is the test of a point against a volume, func_1B0200 and func_1B01F0
 *   change the state of an object, func_15B0A0 creates one part per placement,
 *   and func_18E7D0 and func_18E7F8 set two flags of the mirror object. The
 *   meaning of the switched mirror flags and of the linked objects is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x15AD38; one complete USA placement
 */

/* LEVEL_05.REL:0x15AD38 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Actor Actor;
typedef struct Volume Volume;

typedef struct {
    char pad_00[4];
    unsigned char multiple_04;
} MirrorParams;

typedef struct {
    Actor *mirrors_00[7];
    unsigned int count_1C;
} MirrorState;

typedef struct {
    Actor *mirror_00;
    char pad_04[8];
    Actor *door_0C;
    Volume *activation_10;
    char pad_14[4];
    Actor *controlled_18[4];
} Params;

struct Actor {
    float right_00[4];
    char pad_10[0x20];
    Vec4 pos_30;
    char pad_40[5];
    unsigned char mode_45;
    unsigned char phase_46;
    char pad_47[0x0D];
    void *params_54;
    MirrorState *state_58;
    char pad_5C[8];
    int flags_64;
};

extern const Vec4 D_001F6688[7];
extern const Vec4 D_0020E0E0;
extern void *func_0198F0(void);
extern int func_082088(Volume *volume, const void *point);
extern void func_1B0200(char *object);
extern void func_1B01F0(char *object);
extern void func_079CF8(char *object, int enable);
extern void func_15B0A0(Actor *controller, const Vec4 *offset);
extern char *func_0011D8(void);
extern int func_014C50(float *right, Vec4 *direction);
extern void func_18E7D0(char *object, int enable);
extern void func_18E7F8(char *object, int enable);
extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Clear(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Normalize(Vec4 *out, const Vec4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inv;

    if (len < 2.384185791015625e-07f) {
        out->x = v->x;
        out->y = v->y;
        out->z = v->z;
        return 0.0f;
    }
    length = Sqrt(len);
    inv = 1.0f / length;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
    return length;
}

void func_15AD38(Actor *object, float step)
{
    Params *params = object->params_54;
    MirrorState *state = object->state_58;
    unsigned char mode = object->mode_45;
    Vec4 direction;

    if (mode == 0) {
        if (object->phase_46 == 0) {
            if (func_082088(params->activation_10, func_0198F0())) {
                params->door_0C->flags_64 &= ~0x10;
                object->phase_46 = 1;
                if (params->controlled_18[0] != 0)
                    func_1B0200((char *)params->controlled_18[0]);
                if (params->controlled_18[1] != 0)
                    func_1B0200((char *)params->controlled_18[1]);
                if (params->controlled_18[2] != 0)
                    func_1B0200((char *)params->controlled_18[2]);
                if (params->controlled_18[3] != 0)
                    func_1B0200((char *)params->controlled_18[3]);
            }
        } else if (object->phase_46 == 1 && params->door_0C->mode_45 == 0x10) {
            if (((MirrorParams *)params->mirror_00->params_54)->multiple_04 != 0) {
                unsigned int i;

                for (i = 0; i < 7; i++) {
                    func_15B0A0(object, &D_001F6688[i]);
                }
            } else {
                func_15B0A0(object, &D_0020E0E0);
            }
            object->phase_46 = 0;
            object->mode_45 = 1;
        }
    } else if (mode == 1) {
        if (object->phase_46 == 0) {
            if (state->mirrors_00[0]->mode_45 == 9) {
                func_079CF8((char *)params->door_0C, 1);
                object->phase_46 = 1;
            }
        } else if (object->phase_46 == 1) {
            unsigned int i;

            for (i = 0; i < state->count_1C; i++) {
                if (state->mirrors_00[i]->flags_64 & 1) {
                    return;
                }
            }
            if (params->controlled_18[0] != 0)
                func_1B01F0((char *)params->controlled_18[0]);
            if (params->controlled_18[1] != 0)
                func_1B01F0((char *)params->controlled_18[1]);
            if (params->controlled_18[2] != 0)
                func_1B01F0((char *)params->controlled_18[2]);
            if (params->controlled_18[3] != 0)
                func_1B01F0((char *)params->controlled_18[3]);
            object->phase_46 = 3;
        }
    }

    Clear(&direction);
    direction.w = 1.0f;
    Sub(&direction, &((Actor *)func_0011D8())->pos_30, &object->pos_30);
    if (Normalize(&direction, &direction) != 0.0f) {
        if (func_014C50(object->right_00, &direction)) {
            func_18E7D0((char *)params->mirror_00, 1);
        } else {
            func_18E7D0((char *)params->mirror_00, 0);
        }
        func_18E7F8((char *)params->mirror_00, 0);
    }
}
