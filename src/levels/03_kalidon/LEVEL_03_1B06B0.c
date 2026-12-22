/* RAC5 role
 * Symbol: func_1B06B0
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
 *   D_00240DD8 has 14 entries indexed by rand() % 14; the calls receive a copy
 *   of the hero matrix with the joint position in the last row.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1B06B0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1B06B0 */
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

extern Settings *D_0020C62C;
extern unsigned int D_0020C638;
extern int D_00240DD8[14];

extern int rand(void);
extern void func_07CE78(void *object, float *out, int joint);
extern int func_069508(char *object);
extern void func_1E9260(float *position, int flag);
extern void func_1E9628(float strength, int matrix);
extern unsigned int func_1E19C0(void);
extern void func_1E19E0(void *object);
extern void func_1E1B20(void);
extern void func_1E5ED0(void);
extern void func_1E3BD0(float strength, int matrix);
extern void func_1E3A50(Matrix *matrix, float strength);
extern void func_1E1088(void);
extern void func_079618(Object *object, unsigned int color, int a, int b);
extern void func_1E15D0(void *object);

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
    func_07CE78(hero->body, &out->x, D_00240DD8[joint]);
}

void func_1B06B0(Hero *hero)
{
    if (D_0020C62C->disabled && hero->armor == 5) {
        func_1E5ED0();
        return;
    }
    if (hero->body == 0 || hero->body->model == 0 || hero->body->model->hash != 0x36919224 || D_0020C62C->disabled)
        return;
    switch (hero->armor) {
    case 2: {
        Vec3 position;
        unsigned int i;

        if (hero->speed != 0.0f && D_0020C638 % 5 == 0) {
            GetJointPosition(hero, &position, RandomRange(14));
            func_1E9260(&position.x, 0);
        }
        if (!func_069508((char *)hero)) {
            for (i = 0; i < 4; i++) {
                int joint = RandomRange(14);
                Matrix matrix;

                CopyMatrix(&matrix, &hero->matrix);
                func_07CE78(hero->body, &position.x, D_00240DD8[joint]);
                SetPosition(&matrix, &position);
                func_1E9628(3.0f, (int)&matrix);
            }
        }
        break;
    }
    case 4:
        if (func_1E19C0() == 0 && (hero->shield->flags & 0x200))
            func_1E19E0(hero->body);
        if (func_1E19C0() != 0)
            func_1E1B20();
        break;
    case 5:
        func_1E5ED0();
        break;
    case 7:
        func_1E1088();
        break;
    case 6: {
        unsigned int i;

        if (!func_069508((char *)hero)) {
            for (i = 0; i < 4; i++) {
                int joint = RandomRange(14);
                Matrix matrix;
                Vec3 position;

                CopyMatrix(&matrix, &hero->matrix);
                func_07CE78(hero->body, &position.x, D_00240DD8[joint]);
                SetPosition(&matrix, &position);
                if (hero->speed != 0.0f)
                    func_1E3A50(&matrix, 1.0f);
                else
                    func_1E3BD0(1.0f, (int)&matrix);
            }
        }
        break;
    }
    case 13:
        if (hero->weapon == 1 && hero->gadget != 0 && !(hero->gadget->flags & 0x20)) {
            func_079618(hero->gadget, 0xCC000000, 1, 0);
            func_1E15D0(hero->gadget);
        }
        break;
    }
}
