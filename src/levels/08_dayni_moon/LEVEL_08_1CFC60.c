/* RAC5 role
 * Symbol: func_1CFC60
 * Name: UpdateArmorEffects
 * Kind: inferred
 * Subsystem: Player effects / Armor
 * Confidence: medium
 * Behavior: Runs the visual effect of the armor index stored at hero +0x5D0.
 *   It needs a body model with hash 0x36919224 and a clear disable byte in the
 *   settings; index 5 still updates the highlight timer when effects are
 *   disabled. Indices 2 and 6 emit particles at random body joints with the
 *   hero orientation, 4 starts or updates the linked records, 5 updates the
 *   highlight, 7 updates the overlay fade and 13 colors the gadget model and
 *   spawns its effects.
 * Evidence: The switch on +0x5D0 selects the effect calls; the joint table
 *   D_002730C8 has 14 entries indexed by rand() % 14; the calls receive a copy
 *   of the hero matrix with the joint position in the last row.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1CFC60; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1CFC60 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad_00[0x24];
    unsigned int hash;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
    char pad_44[0x20];
    unsigned int flags;
} Object;

typedef struct {
    Matrix matrix;
    char pad_040[0x230];
    float speed;
    char pad_274[0x328];
    Object *body;
    char pad_5A0[4];
    Object *gadget;
    char pad_5A8[0x10];
    Object *shield;
    char pad_5BC[0x14];
    int armor;
    char pad_5D4[0x3CC];
    int weapon;
} Hero;

typedef struct {
    char pad_0000[0x1C7E];
    signed char disabled;
} Settings;

extern Settings *D_0023CB2C;
extern unsigned int D_0023CB38;
extern int D_002730C8[14];

extern int rand(void);
extern void func_085008(void *object, float *out, int joint);
extern int func_0703C8(char *object);
extern void func_2185B8(float *position, int flag);
extern void func_218980(float strength, int matrix);
extern unsigned int func_210D18(void);
extern void func_210D38(void *object);
extern void func_210E78(void);
extern void func_215228(void);
extern void func_212F28(float strength, int matrix);
extern void func_212DA8(Matrix *matrix, float strength);
extern void func_2103E0(void);
extern void func_0810A8(Object *object, unsigned int color, int a, int b);
extern void func_210928(void *object);

static __inline__ void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static __inline__ void SetPosition(Matrix *out, const Vec3 *in)
{
    out->position.x = in->x;
    out->position.y = in->y;
    out->position.z = in->z;
}

static __inline__ int RandomRange(int count)
{
    return rand() % count;
}

static __inline__ void GetJointPosition(Hero *hero, Vec3 *out, int joint)
{
    func_085008(hero->body, &out->x, D_002730C8[joint]);
}

void func_1CFC60(Hero *hero)
{
    if (D_0023CB2C->disabled && hero->armor == 5) {
        func_215228();
        return;
    }
    if (hero->body == 0 || hero->body->model == 0 || hero->body->model->hash != 0x36919224 || D_0023CB2C->disabled)
        return;
    switch (hero->armor) {
    case 2: {
        Vec3 position;
        unsigned int i;

        if (hero->speed != 0.0f && D_0023CB38 % 5 == 0) {
            GetJointPosition(hero, &position, RandomRange(14));
            func_2185B8(&position.x, 0);
        }
        if (!func_0703C8((char *)hero)) {
            for (i = 0; i < 4; i++) {
                int joint = RandomRange(14);
                Matrix matrix;

                CopyMatrix(&matrix, &hero->matrix);
                func_085008(hero->body, &position.x, D_002730C8[joint]);
                SetPosition(&matrix, &position);
                func_218980(3.0f, (int)&matrix);
            }
        }
        break;
    }
    case 4:
        if (func_210D18() == 0 && (hero->shield->flags & 0x200))
            func_210D38(hero->body);
        if (func_210D18() != 0)
            func_210E78();
        break;
    case 5:
        func_215228();
        break;
    case 7:
        func_2103E0();
        break;
    case 6: {
        unsigned int i;

        if (!func_0703C8((char *)hero)) {
            for (i = 0; i < 4; i++) {
                int joint = RandomRange(14);
                Matrix matrix;
                Vec3 position;

                CopyMatrix(&matrix, &hero->matrix);
                func_085008(hero->body, &position.x, D_002730C8[joint]);
                SetPosition(&matrix, &position);
                if (hero->speed != 0.0f)
                    func_212DA8(&matrix, 1.0f);
                else
                    func_212F28(1.0f, (int)&matrix);
            }
        }
        break;
    }
    case 13:
        if (hero->weapon == 1 && hero->gadget != 0 && !(hero->gadget->flags & 0x20)) {
            func_0810A8(hero->gadget, 0xCC000000, 1, 0);
            func_210928(hero->gadget);
        }
        break;
    }
}
