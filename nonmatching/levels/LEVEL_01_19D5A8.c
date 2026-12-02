/* USA REL, pinned compiler and linker.
 * 1108/1076 text bytes, first difference 0x0.
 * Packed table first difference 0x4.
 * Revisit the original stack overlap between the matrix and position temporaries in states 2 and 6.
 */
typedef struct {
    float rows[4][4];
} Matrix;

typedef struct {
    unsigned char pad00[0x24];
    unsigned int tag;
} Model;

typedef struct {
    unsigned char pad00[0x40];
    Model *model;
    unsigned char pad44[0x20];
    unsigned int flags;
} ModelInstance;

typedef struct {
    Matrix transform;
    unsigned char pad040[0x230];
    float motion;
    unsigned char pad274[0x328];
    ModelInstance *primary;
    unsigned char pad5a0[4];
    ModelInstance *secondary;
    unsigned char pad5a8[0x10];
    ModelInstance *effects;
    unsigned char pad5bc[0x14];
    int state;
    unsigned char pad5d4[0x3cc];
    int pending;
} Actor;

typedef struct {
    unsigned char pad0000[0x1c7e];
    signed char suppress_effects;
} EffectSettings;

extern EffectSettings *D_001F3FAC;
extern unsigned int D_001F3FB8;
extern int D_00225568[14];

extern int rand(void);
extern void func_07D098(void *, float *, int);
extern int func_06AB80(char *);
extern void func_1D7260(float *, int);
extern void func_1D7628(float, int);
extern unsigned int func_1D1228(void);
extern void func_1D1248(void *);
extern void func_1D1388(void);
extern void func_1D3ED0(void);
extern void func_1D1BD0(float, int);
extern void func_1D1A50(float, const Matrix *);
extern void func_1D08F0(void);
extern int func_079820(ModelInstance *, unsigned int, int, int);
extern void func_1D0E38(void *);

void func_19D5A8(Actor *actor)
{
    ModelInstance *primary;

    if (D_001F3FAC->suppress_effects && actor->state == 5) {
        func_1D3ED0();
        return;
    }

    primary = actor->primary;
    if (!primary || !primary->model || primary->model->tag != 0x36919224 ||
        D_001F3FAC->suppress_effects) {
        return;
    }

    switch (actor->state) {
    case 2: {
        float position[4];
        unsigned int i;

        if (actor->motion != 0.0f && D_001F3FB8 % 5U == 0) {
            int joint = rand() % 14;

            func_07D098(actor->primary, position, D_00225568[joint]);
            func_1D7260(position, 0);
        }
        if (func_06AB80((char *)actor) == 0) {
            for (i = 0; i < 4; ++i) {
                int joint = rand() % 14;
                Matrix transform = actor->transform;

                func_07D098(actor->primary, position, D_00225568[joint]);
                transform.rows[3][0] = position[0];
                transform.rows[3][1] = position[1];
                transform.rows[3][2] = position[2];
                func_1D7628(3.0f, (int)&transform);
            }
        }
        break;
    }
    case 4:
        if (func_1D1228() == 0 && (actor->effects->flags & 0x200)) {
            func_1D1248(actor->primary);
        }
        if (func_1D1228() != 0) {
            func_1D1388();
        }
        break;
    case 5:
        func_1D3ED0();
        break;
    case 6: {
        unsigned int i;

        if (func_06AB80((char *)actor) == 0) {
            for (i = 0; i < 4; ++i) {
                int joint = rand() % 14;
                Matrix transform = actor->transform;
                float position[4];

                func_07D098(actor->primary, position, D_00225568[joint]);
                transform.rows[3][0] = position[0];
                transform.rows[3][1] = position[1];
                transform.rows[3][2] = position[2];
                if (actor->motion == 0.0f) {
                    func_1D1BD0(1.0f, (int)&transform);
                } else {
                    func_1D1A50(1.0f, &transform);
                }
            }
        }
        break;
    }
    case 7:
        func_1D08F0();
        break;
    case 13:
        if (actor->pending == 1 && actor->secondary &&
            !(actor->secondary->flags & 0x20)) {
            func_079820(actor->secondary, 0xCC000000U, 1, 0);
            func_1D0E38(actor->secondary);
        }
        break;
    }
}
