/* RAC5 role
 * Symbol: func_02E038
 * Name: InitPlayer
 * Kind: descriptive
 * Subsystem: Player
 * Confidence: high
 * Behavior: Gives the player object its start values. It copies the default
 *   placement, sets up the smoothing records for direction, lean and scale,
 *   the speed and gravity values, the state numbers and about thirty state
 *   flags, and two random wait times between about 10 and 24. Then it calls
 *   ten setup functions of the player's parts, releases one attached object,
 *   clears a flag of another one, prepares two effect records with bone
 *   numbers 0x63 to 0x67 and 0x5C to 0x60, and turns the player shadow on.
 * Evidence: Writes g_bRenderPlayerShadow at the end. The fields 0x100 to
 *   0x104, 0x200, 0x331 and 0x960 are the state, heading, ground and flag
 *   fields of the player in LEVEL_01_04FC98 and LEVEL_01_049C28. func_012DC8
 *   and func_012DE8 fill the smoothing records.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x02E0F8
 */

/* LEVEL_22.REL:0x02E0F8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float m[9];
} Matrix3;

typedef struct {
    float value;
    float target;
    int active;
    float gain;
    float damping;
    float limit;
} Smooth;

typedef struct {
    Vec4 value;
    Vec4 target;
    Vec4 speed;
    float gain;
    float damping;
    float limit;
} SmoothVector;

typedef struct {
    int kind_00;
    int bone_04;
    int bone_08;
    int bone_0C;
    Vec3 axis_10;
    Vec3 axis_1C;
    Vec3 axis_28;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    Vec3 axis_4C;
} TrailSetup;

typedef struct {
    char pad_00[0x64];
    int flags_64;
} Object;

typedef struct {
    TrailSetup setup_00;
    char pad_58[0x160];
} Trail;

typedef struct {
    Matrix matrix_00;
    char pad_40[0xC0];
    short state_100;
    short nextState_102;
    short stateTime_104;
    char pad_106[0xA];
    float speed_110;
    float speed_114;
    float speed_118;
    float speed_11C;
    float gravity_120;
    float gravity_124;
    char pad_128[0xC];
    float field_134;
    float field_138;
    char pad_13C[8];
    float field_144;
    char pad_148[0xC];
    float field_154;
    char pad_158[8];
    int field_160;
    int field_164;
    int field_168;
    char pad_16C[0x48];
    Vec4 velocity_1B4;
    SmoothVector direction_1C4;
    SmoothVector heading_200;
    Smooth lean_23C;
    Smooth scale_254;
    float field_26C;
    float field_270;
    float field_274;
    Vec4 lastPosition_278;
    char pad_288[0x20];
    Vec3 lastForward_2A8;
    char pad_2B4[0xC];
    float idleTime_2C0;
    char pad_2C4[0x18];
    Smooth tilt_2DC;
    SmoothVector ground_2F4;
    char pad_330;
    unsigned char grounded_331;
    char pad_332[0x36];
    float field_368;
    int field_36C;
    char pad_370[0x1C8];
    unsigned char field_538;
    char pad_539[0x3B];
    int field_574;
    char pad_578[0x24];
    Object *object_59C;
    char pad_5A0[0x34];
    Object *object_5D4;
    char pad_5D8[0x14];
    Trail trail_5EC;
    char pad_7A4[4];
    Trail trail_7A8;
    unsigned long flags_960;
    unsigned long flags_968;
    char pad_970[0x14];
    int field_984;
    char pad_988[0xC];
    float field_994;
    char pad_998[0xEC];
    float blinkTime_A84;
    int blinkState_A88;
    float blinkPeriod_A8C;
    float waitTime_A90;
    int field_A94;
    float field_A98;
    float field_A9C;
    float field_AA0;
    Vec3 offset_AA4;
    char pad_AB0[4];
    Matrix3 rotation_AB4;
    char pad_AD8[4];
    Matrix matrix_ADC;
    char pad_B1C[0xC];
    float field_B28;
    float field_B2C;
    char pad_B30[0x264];
    float field_D94;
    char pad_D98[0xC];
    int field_DA4;
    char pad_DA8[0xC];
    int field_DB4;
    char pad_DB8[0x1C];
    int field_DD4;
    char pad_DD8[0x138];
    unsigned long flags_F10;
    char pad_F18[0x98];
    float field_FB0;
    char pad_FB4[0xC];
    float field_FC0;
    float field_FC4;
    char pad_FC8[4];
    unsigned char field_FCC;
    char pad_FCD[0x1F];
    int field_FEC;
} Player;

extern Matrix D_00175240;
extern Matrix3 D_00175280;
extern Vec4 D_001752F8;
extern Vec4 D_00175308;
extern unsigned char g_bRenderPlayerShadow;

extern int rand(void);
extern void func_012DC8(Smooth *smooth, float value, float gain, float damping, float limit);
extern void func_012DE8(SmoothVector *smooth, const Vec4 *value, float gain, float damping, float limit);
extern void func_01E008(Player *p);
extern void func_023208(Trail *trail, const TrailSetup *setup);
extern void func_043EC0(Player *p);
extern void func_045480(Player *p);
extern void func_0465C0(Player *p);
extern void func_046FF0(void);
extern void func_04D4A8(Player *p);
extern void func_0516F0(void);
extern void func_0527F8(Player *p);
extern void func_058AC8(Player *p);
extern void func_05E940(Player *p);
extern void func_060B18(Player *p);
extern void func_06F170(Object *object, int notify);
extern void func_0FE3B8(Vec3 *v, float x, float y, float z);

static __inline__ void Copy4(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Copy3(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Clear3(Vec3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->position.x = m->position.x;
    out->position.y = m->position.y;
    out->position.z = m->position.z;
    out->position.w = m->position.w;
}

static __inline__ float RandomRange(float low, float high)
{
    return low + (high - low) * (rand() * 4.656612873077393e-10f);
}

void func_02E038(Player *p)
{
    TrailSetup setup;

    CopyMatrix(&p->matrix_00, &D_00175240);
    Copy4(&p->lastPosition_278, &p->matrix_00.position);
    Copy4(&p->velocity_1B4, &D_001752F8);
    p->field_26C = 0.0f;
    p->idleTime_2C0 = 25.0004978f;
    func_012DE8(&p->heading_200, &p->matrix_00.forward, 0.3f, 0.2f, 10000.0f);
    func_012DC8(&p->lean_23C, 0.0f, 0.1f, 0.2f, 100000.0f);
    func_012DC8(&p->scale_254, 1.0f, 0.1f, 0.2f, 100000.0f);
    p->field_270 = 0.0f;
    p->field_274 = 0.0f;
    func_012DE8(&p->direction_1C4, &p->matrix_00.forward, 0.3f, 0.2f, 10000.0f);
    Copy3(&p->lastForward_2A8, (Vec3 *)&p->matrix_00.forward);
    p->rotation_AB4 = D_00175280;
    Clear3(&p->offset_AA4);
    p->field_168 = 0;
    p->field_138 = 0.0f;
    p->field_134 = 0.0f;
    p->field_144 = 0.0f;
    p->field_154 = 0.0f;
    p->field_160 = 0;
    p->field_164 = 0;
    p->field_B28 = 0.0f;
    p->gravity_120 = -0.0172799993f;
    p->gravity_124 = -0.00288000004f;
    p->speed_110 = (0.17f * STEP);
    p->speed_114 = (0.08f * STEP);
    p->speed_118 = (0.3f * STEP);
    p->speed_11C = (0.030000001f * STEP);
    p->field_B2C = 100.0f;
    func_012DC8(&p->tilt_2DC, 0.0f, 0.1f, 0.2f, 100000.0f);
    func_012DE8(&p->ground_2F4, &D_00175308, 0.1f, 0.2f, 100000.0f);
    p->grounded_331 = 0;
    p->state_100 = 0;
    p->nextState_102 = -1;
    p->stateTime_104 = 0;
    p->field_36C = 0;
    p->field_538 = 0;
    func_060B18(p);
    p->flags_960 &= ~(1UL << 33);
    p->flags_960 |= 1UL << 34;
    p->flags_960 |= 1UL << 35;
    p->flags_960 |= 1UL << 32;
    p->flags_960 &= ~(1UL << 36);
    p->flags_960 &= ~(1UL << 37);
    p->flags_960 &= ~(1UL << 38);
    p->flags_960 &= ~(1UL << 39);
    p->flags_960 |= 1UL << 42;
    p->flags_960 &= ~(1UL << 43);
    p->flags_960 &= ~(1UL << 44);
    p->flags_960 &= ~(1UL << 45);
    p->flags_960 |= 1UL << 47;
    p->flags_960 &= ~(1UL << 46);
    p->flags_960 &= ~(1UL << 49);
    p->flags_960 &= ~(1UL << 50);
    p->flags_960 &= ~(1UL << 52);
    p->flags_960 &= ~(1UL << 56);
    p->flags_960 &= ~(1UL << 57);
    p->flags_960 &= ~(1UL << 58);
    p->flags_960 &= ~(1UL << 59);
    p->flags_960 &= ~(1UL << 60);
    p->flags_960 &= ~(1UL << 61);
    p->flags_960 &= ~(1UL << 62);
    p->flags_960 |= 1UL << 63;
    p->flags_968 &= ~0x20UL;
    p->flags_968 |= 0x80;
    p->flags_968 |= 0x100;
    p->flags_F10 &= ~0x20UL;
    p->field_984 = 0;
    p->field_368 = 0.6f;
    p->blinkTime_A84 = RandomRange(10.0001993f, 24.0004787f);
    p->waitTime_A90 = RandomRange(10.0001993f, 24.0004787f);
    p->field_A94 = 0x4A;
    p->blinkState_A88 = 2;
    p->blinkPeriod_A8C = 24.000479f;
    p->field_FB0 = 0.8f;
    p->field_A98 = 0.0f;
    p->field_A9C = 0.0f;
    p->field_AA0 = 0.0f;
    p->field_DA4 = 0;
    p->field_DB4 = 0;
    p->field_D94 = 0.0f;
    p->field_994 = 0.0f;
    p->matrix_ADC = D_00175240;
    p->field_FEC = 0;
    func_043EC0(p);
    func_0465C0(p);
    func_0527F8(p);
    func_045480(p);
    ((void (*)(Player *p))func_046FF0)(p);
    func_05E940(p);
    func_04D4A8(p);
    func_0516F0();
    func_058AC8(p);
    func_01E008(p);
    if (p->object_5D4 != 0) {
        func_06F170(p->object_5D4, 1);
        p->object_5D4 = 0;
    }
    if (p->object_59C != 0)
        p->object_59C->flags_64 &= ~8;
    setup.field_44 = -50.0f;
    setup.field_48 = -10.0f;
    setup.kind_00 = 0x67;
    setup.bone_04 = 0x63;
    setup.bone_08 = 0x64;
    setup.bone_0C = 0x65;
    setup.field_34 = 2.0f;
    setup.field_38 = 0.0f;
    setup.field_3C = 0.75f;
    setup.field_40 = -0.3f;
    func_0FE3B8(&setup.axis_10, 0.0f, -1.0f, 0.0f);
    func_0FE3B8(&setup.axis_1C, 0.0f, -1.0f, 0.0f);
    func_0FE3B8(&setup.axis_28, 0.0f, -1.0f, 0.0f);
    func_0FE3B8(&setup.axis_4C, 1.0f, 0.0f, 0.0f);
    func_023208(&p->trail_5EC, &setup);
    setup.field_44 = -50.0f;
    setup.field_48 = -10.0f;
    setup.kind_00 = 0x60;
    setup.bone_04 = 0x5C;
    setup.bone_08 = 0x5D;
    setup.bone_0C = 0x5E;
    setup.field_34 = 2.0f;
    setup.field_38 = 0.0f;
    setup.field_3C = 0.75f;
    setup.field_40 = -0.3f;
    func_0FE3B8(&setup.axis_10, 0.0f, -1.0f, 0.0f);
    func_0FE3B8(&setup.axis_1C, 0.0f, -1.0f, 0.0f);
    func_0FE3B8(&setup.axis_28, 0.0f, -1.0f, 0.0f);
    func_0FE3B8(&setup.axis_4C, 1.0f, 0.0f, 0.0f);
    func_023208(&p->trail_7A8, &setup);
    p->field_DD4 = 0;
    p->field_FCC = 0;
    p->field_574 = 0;
    p->field_FC0 = 0.0f;
    p->field_FC4 = 0.0f;
    g_bRenderPlayerShadow = 1;
}
