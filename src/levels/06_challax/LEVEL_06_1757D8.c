/* RAC5 role
 * Symbol: func_1757D8
 * Name: LaserTracer_AimPose
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: medium
 * Behavior: Pose callback of the player while the Laser Tracer fires. On the
 *   first call it computes the direction in which one bone of the player
 *   points, stores it with its two angles in the tracer and switches smoothing
 *   on. On later calls it builds a basis along the stored direction, turns it
 *   into the space of the bone, makes it orthonormal again and writes it to
 *   the rotation of the pose. It then copies that rotation to two other
 *   entries of the pose, sets two more from D_00382D08 and passes the player
 *   on to func_036858.
 * Evidence: The accepted update of the class LaserTracer installs this
 *   function as a player method at 0xE0 while the weapon fires and moves the
 *   same two angles with a spring. func_085148 gets a bone matrix, func_119870
 *   converts a matrix to a quaternion and func_11CAB0 converts a direction to
 *   angles. Which bone D_001FCD08 selects is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1757D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1757D8 */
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
} Quat;

typedef struct {
    Vec3 row[3];
} Matrix3;

typedef struct {
    Quat row[4];
} Matrix4;

typedef struct {
    float value;
    float rate;
    float target;
} Spring;

typedef struct {
    char pad00[0x1C];
    unsigned char smooth;
    char pad1D[3];
    Vec3 direction;
    Spring yaw;
    Spring pitch;
} Tracer;

typedef struct {
    char pad00[0x58];
    Tracer *tracer;
} Weapon;

typedef struct {
    char pad00[0x34];
    Quat start;
    char pad44[0x34];
    Quat arm;
    Quat previous;
    char pad98[4];
    Quat first;
    char padAC[0x34];
    Quat second;
} ArmPose;

typedef struct {
    char pad00[0x36C];
    ArmPose pose;
    char pad45C[0x148];
    Weapon *weapon;
} Player;

typedef struct {
    char pad00[0xE4];
    Player *player;
} Model;

typedef struct {
    Matrix4 matrix;
    char pad40[8];
    Model *model;
} Object;

extern unsigned char D_001FCD08;
extern Matrix3 D_00210900;
extern Quat D_00382D08;

extern float sqrtf(float x);

extern void func_085148(Model *model, Matrix4 *out, int bone);
extern void func_119738(Matrix3 *out, const Quat *rotation);
extern void func_11ED70(Matrix3 *out, Matrix3 *a, Matrix4 *b);
extern void func_11CB30(Matrix3 *out, Matrix3 *in, int flag);
extern void func_11EBF8(Matrix3 *out, Matrix3 *a, Matrix3 *b);
extern void func_11CAB0(float *yaw, float *pitch, Vec3 *direction);
extern void func_11CB80(Matrix3 *out, Matrix4 *in, int flag);
extern void func_11CC88(Matrix3 *out, Matrix4 *in, int flag);
extern void func_11D9E8(Vec3 *right, Vec3 *up, Vec3 *forward);
extern void func_11D4F0(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *up_hint, Vec3 *right_hint);
extern void func_119870(Quat *out, const Matrix3 *matrix);
extern void func_036858(Object *object);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(Vec3 *out, const Vec3 *in)
{
    float length = Length(in);
    float scale = 1.0f / length;

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void NormalizeRows(Matrix3 *out, const Matrix3 *in)
{
    Normalize(&out->row[0], &in->row[0]);
    Normalize(&out->row[1], &in->row[1]);
    Normalize(&out->row[2], &in->row[2]);
}

static __inline__ void Orthonormalize(Matrix3 *m)
{
    Matrix3 n;

    NormalizeRows(&n, m);
    func_11D4F0(&m->row[0], &m->row[1], &n.row[2], &n.row[1], &n.row[0]);
    Copy(&m->row[2], &n.row[2]);
}

static __inline__ void LookAlong(Matrix3 *m, Vec3 *forward)
{
    func_11D9E8(&m->row[0], &m->row[1], forward);
    Copy(&m->row[2], forward);
}

void func_1757D8(Object *object)
{
    Matrix4 bone;
    Matrix3 rotation;
    Matrix3 aim;
    Matrix3 basis;
    Matrix3 turned;
    Matrix3 local;
    Model *model = object->model;
    Player *player = model->player;
    Tracer *tracer = player->weapon->tracer;
    ArmPose *pose = &player->pose;

    func_085148(model, &bone, D_001FCD08);
    if (!tracer->smooth) {
        func_119738(&rotation, &player->pose.arm);
        func_11ED70(&aim, &rotation, &bone);
        func_11CB30(&basis, &D_00210900, 0);
        func_11EBF8(&turned, &basis, &aim);
        tracer->direction = turned.row[2];
        func_11CAB0(&tracer->yaw.value, &tracer->pitch.value, &tracer->direction);
        tracer->yaw.rate = 0.0f;
        tracer->pitch.rate = 0.0f;
        tracer->smooth = 1;
    } else {
        func_11CB80(&rotation, &bone, 0);
        func_11CC88(&aim, &object->matrix, 0);
        LookAlong(&basis, &tracer->direction);
        func_11EBF8(&basis, &D_00210900, &basis);
        func_11EBF8(&local, &basis, &rotation);
        Orthonormalize(&local);
        func_119870(&player->pose.arm, &local);
    }
    pose->previous = pose->arm;
    pose->start = pose->arm;
    pose->first = D_00382D08;
    pose->second = D_00382D08;
    func_036858(object);
}
