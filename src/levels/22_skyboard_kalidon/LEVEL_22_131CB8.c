/* RAC5 role
 * Symbol: func_131CB8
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
 *   D_0017B8D8 has 14 entries indexed by rand() % 14; the calls receive a copy
 *   of the hero matrix with the joint position in the last row.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x131CB8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x131CB8 */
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

extern Settings *D_0015332C;
extern unsigned int D_00153338;
extern int D_0017B8D8[14];

extern int rand(void);
extern void func_06FA70(void *object, float *out, int joint);
extern int func_060788(char *object);
extern void func_13DFF8(float *position, int flag);
extern void func_13E3C0(float strength, int matrix);
extern unsigned int func_13C818(void);
extern void func_13C838(void *object);
extern void func_13C978(void);
extern void func_13D6A8(void);
extern void func_13D1C0(float strength, int matrix);
extern void func_13D040(Matrix *matrix, float strength);
extern void func_13BEE0(void);
extern void func_06C1E0(Object *object, unsigned int color, int a, int b);
extern void func_13C428(void *object);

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
    func_06FA70(hero->body, &out->x, D_0017B8D8[joint]);
}

void func_131CB8(Hero *hero)
{
    if (D_0015332C->disabled && hero->armor == 5) {
        func_13D6A8();
        return;
    }
    if (hero->body == 0 || hero->body->model == 0 || hero->body->model->hash != 0x36919224 || D_0015332C->disabled)
        return;
    switch (hero->armor) {
    case 2: {
        Vec3 position;
        unsigned int i;

        if (hero->speed != 0.0f && D_00153338 % 5 == 0) {
            GetJointPosition(hero, &position, RandomRange(14));
            func_13DFF8(&position.x, 0);
        }
        if (!func_060788((char *)hero)) {
            for (i = 0; i < 4; i++) {
                int joint = RandomRange(14);
                Matrix matrix;

                CopyMatrix(&matrix, &hero->matrix);
                func_06FA70(hero->body, &position.x, D_0017B8D8[joint]);
                SetPosition(&matrix, &position);
                func_13E3C0(3.0f, (int)&matrix);
            }
        }
        break;
    }
    case 4:
        if (func_13C818() == 0 && (hero->shield->flags & 0x200))
            func_13C838(hero->body);
        if (func_13C818() != 0)
            func_13C978();
        break;
    case 5:
        func_13D6A8();
        break;
    case 7:
        func_13BEE0();
        break;
    case 6: {
        unsigned int i;

        if (!func_060788((char *)hero)) {
            for (i = 0; i < 4; i++) {
                int joint = RandomRange(14);
                Matrix matrix;
                Vec3 position;

                CopyMatrix(&matrix, &hero->matrix);
                func_06FA70(hero->body, &position.x, D_0017B8D8[joint]);
                SetPosition(&matrix, &position);
                if (hero->speed != 0.0f)
                    func_13D040(&matrix, 1.0f);
                else
                    func_13D1C0(1.0f, (int)&matrix);
            }
        }
        break;
    }
    case 13:
        if (hero->weapon == 1 && hero->gadget != 0 && !(hero->gadget->flags & 0x20)) {
            func_06C1E0(hero->gadget, 0xCC000000, 1, 0);
            func_13C428(hero->gadget);
        }
        break;
    }
}
