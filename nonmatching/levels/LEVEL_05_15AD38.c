/* USA LEVEL_05.REL:0x15AD38. Updates the DreamMirror controller.
 * Measured divpad at 864 of 872 bytes, with 194 differing words from +0x28.
 * Revisit the state-machine branch layout and the volume check call.
 */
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
    unsigned int flags_64;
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
extern int func_014C50(float *right, float *direction);
extern void func_18E7D0(char *object, int enable);
extern void func_18E7F8(char *object, int enable);
extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);

void func_15AD38(Actor *object, float step)
{
    unsigned int i;
    unsigned int count;
    Params *params = object->params_54;
    MirrorState *state = object->state_58;
    unsigned char mode = object->mode_45;
    Vec4 *viewer;
    float direction[4];
    float length2;
    float length;
    float inv;

    if (mode == 0) {
        if (object->phase_46 == 0) {
            if (func_082088(params->activation_10, func_0198F0())) {
                params->door_0C->flags_64 &= ~0x10u;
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
                for (i = 0; i < 7; ++i) {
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
            count = state->count_1C;
            for (i = 0; i < count; ++i) {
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

    memset(direction, 0, sizeof(direction));
    direction[3] = 1.0f;
    viewer = &((Actor *)func_0011D8())->pos_30;
    direction[0] = viewer->x - object->pos_30.x;
    direction[1] = viewer->y - object->pos_30.y;
    direction[2] = viewer->z - object->pos_30.z;
    length2 = direction[0] * direction[0] + direction[1] * direction[1] +
              direction[2] * direction[2];
    length = 0.0f;
    if (!(length2 < 2.3841858e-7f)) {
        length = sqrtf(length2);
        inv = 1.0f / length;
        direction[0] *= inv;
        direction[1] *= inv;
        direction[2] *= inv;
    }
    if (length != 0.0f) {
        if (func_014C50(object->right_00, direction)) {
            func_18E7D0((char *)params->mirror_00, 1);
        } else {
            func_18E7D0((char *)params->mirror_00, 0);
        }
        func_18E7F8((char *)params->mirror_00, 0);
    }
}
