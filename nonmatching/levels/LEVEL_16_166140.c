/* USA LEVEL_16.REL 0x166140, 392-byte body.
 * Measured pinned links 380 bytes with 89 differing words.
 * The first differing byte is at +0x1C.
 * Recover the original Matrix3 local storage and copy order before retrying the frame and scheduling.
 */
typedef struct Obj Obj;

typedef struct {
    float values[9];
} Matrix3;

typedef struct {
    int first;
    char padding[0x3c];
    int at40;
} State;

struct Obj {
    float matrix[16];
    unsigned char padding40[5];
    unsigned char state;
    char padding46[0x12];
    State *data;
    char padding5c[0x1b];
    unsigned char at77;
};

typedef struct {
    char prefix[0xc];
    Obj *objects;
    char padding10[0x14];
    unsigned int key;
    char padding28[8];
    unsigned int count;
    char padding34[0x10];
} Resource;

typedef struct {
    char prefix[0x34];
    Resource *resources;
    unsigned int count;
} ResourceList;

typedef struct {
    char prefix[0x1c];
    unsigned int flags;
} FlagSource;

extern ResourceList *D_001B48A0;
extern Obj *D_001BE004;
extern Obj *D_001BE008;
extern unsigned int D_001BE00C;
extern const Matrix3 D_001D65D8;
extern FlagSource D_0024E240;
extern unsigned int func_112E00(void);
extern void func_1040F8(float *out, float *a, float *b);
extern void func_166878(char *obj, int enabled);

int func_166140(Obj *obj)
{
    State *data = obj->data;
    Matrix3 rotation;

    data->at40 = 0;
    data->first = 0;
    if (func_112E00())
        return -1;

    if (!D_001BE004) {
        Resource *resource = D_001B48A0->resources;
        unsigned int count = D_001B48A0->count;
        unsigned int i;

        for (i = 0; i < count; ++i, ++resource) {
            if (resource->key == 0x5943ecb5U)
                break;
        }
        if (i < count) {
            D_001BE004 = resource->objects;
            D_001BE008 = (Obj *)((char *)D_001BE004 + resource->count * 0x80);
        }
    }

    rotation = D_001D65D8;
    func_1040F8(obj->matrix, obj->matrix, rotation.values);
    if (obj->state == 1)
        func_166878((char *)obj, 1);
    D_001BE00C = (D_001BE00C & 0xf800ffffU) | (D_0024E240.flags << 16);
    obj->at77 = 0x40;
    return 1;
}
