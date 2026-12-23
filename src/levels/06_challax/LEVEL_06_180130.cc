/* RAC5 role
 * Symbol: func_180130
 * Name: Lvl06MedicTurret_Update
 * Kind: descriptive
 * Subsystem: Actors / Turrets
 * Confidence: high
 * Behavior: Runs one frame of the medic turret by its state. State 0 waits
 *   for the player within five units and a button press, state 1 fades the
 *   screen and seats the player, and state 2 aims and reads the buttons. State
 *   3 fires two beams at the selected target, or at the first thing hit within
 *   thirty units when there is no target. State 4 moves the turret between its
 *   two heights, state 5 plays the closing camera and gives control back, and
 *   state 6 removes the targets and resets the turret after two seconds.
 * Evidence: The class table names this slot Lvl06MedicTurret::update.
 *   func_1816C0 changes the state and shows what each number starts,
 *   func_181B30 selects the target index, func_183E20 creates the beam object
 *   and func_018B30 returns the position of the player. That the object
 *   created with the id 0x370B4473 is the seat or its prop is inferred from
 *   when it is created and removed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x180130; one complete USA placement
 */

/* LEVEL_06.REL:0x180130 */
struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 right, up, forward, position;
};

struct Segment {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
};

struct Contact {
    Vec4 normal;
    Vec4 point;
};

struct Cell {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
};

struct Pool {
    char pad00[0x64];
    Cell *cells;
};

struct Definition {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
};

struct LevelData {
    char pad00[0x34];
    Definition *definitions;
    unsigned int count;
};

struct Moby;

struct TurretData {
    char pad00[4];
    float time;
    char pad08[8];
    Moby *targets[8];
    char pad30[4];
    signed char selected;
    char pad35;
    unsigned char ready;
    unsigned char age;
    char pad38[0x44];
    Vec3 left;
    Vec3 right;
    char pad94[0x14];
    float height;
    Moby *seat;
    float limit;
    float clock;
    Moby *view;
};

struct Turret {
    unsigned short index;
    char pad02;
    unsigned char pool;
    char pad04[0x2C];
    float share;
};

struct Moby {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    TurretData *data;
    Turret *turret;
    unsigned int id;
    char pad60[4];
    unsigned int flags;
    char pad68[8];
    float timer;
};

struct Hero {
    char pad000[0x100];
    short action;
    short wanted;
    char pad104[0x498];
    Moby *body;
    char pad5A0[0x3CC];
    float health;
};

extern "C" {
extern LevelData *D_001F5990;
extern float D_001F774C;
extern Vec3 D_00206D08;
extern char D_00211A38[];
extern int D_00211C50[2];
extern Pool D_0021C478[];
extern Hero D_00221EC0;
extern Matrix D_00383948;

extern float sqrtf(float x);
extern void func_001088(int slot, void *update, Matrix *camera);
extern void *func_001370(float *horizontal, float *vertical, int slot, Matrix *camera);
extern void *func_003008(float *horizontal, float *vertical, int slot, int player);
extern void func_003170(float rate, Vec4 *position, int snap);
extern void func_003970(int a, float value, int b);
extern void func_003998(int a, float value, int b);
extern void func_0039C8(int a, float value, int b);
extern void func_0039F0(int a, int b, float value);
extern void func_016B60(int channel, int value);
extern void func_018B30(Vec4 *position);
extern int func_01F4E0(float distance, float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern void func_0227D8(void);
extern void func_0385E8(int value);
extern void func_038640(int value);
extern void func_038698(int value);
extern int func_067940(Hero *hero);
extern Moby *func_076150(Definition *definition, unsigned int key, Moby *parent, int flags);
extern void func_076268(Moby *moby, int notify);
extern float func_076688(Moby *moby);
extern int func_0766B0(Moby *moby, int mode);
extern void func_076738(Moby *moby, float start, unsigned int animation);
extern void func_080C60(unsigned int value);
extern int func_080E00(int mask);
extern void func_0A07D0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A0808(int index);
extern int func_0AE478(char *line, int index, unsigned int flags);
extern void func_0AFCD0(void *a, char *text, void *c, void *d);
extern char *func_128B80(int id);
extern void func_17DE20(Moby *moby);
extern void func_1816C0(Moby *moby, unsigned char state);
extern void func_181958(Moby *moby, int on, int keep);
extern void func_181A78(Moby *moby);
extern void func_181B30(Moby *moby);
extern void func_181EB8(Moby *moby);
extern void func_181FA0(Moby *moby);
extern void func_182760(Moby *moby);
extern void func_1827A0(Moby *moby);
extern void func_1832D0(Moby *moby, Vec3 *center, Vec4 *velocity);
extern Moby *func_183E20(Matrix *transform, Moby *target, const void *muzzle, const void *point);
extern void func_1B0848(Moby *moby);

void func_180130(Moby *moby);
}

template <class A, class B> inline void Copy(A *out, const B *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

template <class A, class B, class C> inline void Add(A *out, const B *a, const C *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

template <class A, class B, class C> inline void Subtract(A *out, const B *a, const C *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

template <class A, class B> inline void Scale(A *out, const B *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

template <class A, class B> inline void AddScaled(A *out, const B *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

template <class A, class B> inline float Dot(const A *a, const B *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

template <class A, class B, class C> inline void Cross(A *out, const B *a, const C *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

inline void Normalize(Vec4 *v)
{
    float length = Dot(v, v);
    float inverse;

    if (length < 2.3841858e-07f)
        return;
    inverse = 1.0f / sqrtf(length);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

inline void MakeBasis(Matrix *matrix, const Vec3 *up)
{
    Normalize(&matrix->forward);
    matrix->forward.w = 0.0f;
    Cross(&matrix->right, up, &matrix->forward);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}

inline void CloseMatrix(Matrix *matrix)
{
    matrix->right.w = 0.0f;
    matrix->up.w = 0.0f;
    matrix->forward.w = 0.0f;
    matrix->position.w = 1.0f;
}

template <class P> inline void AimBeam(Matrix *matrix, const Vec3 *muzzle, const P *point, const Vec3 *up)
{
    Copy(&matrix->position, muzzle);
    Subtract(&matrix->forward, point, &matrix->position);
    MakeBasis(matrix, up);
}

inline Definition *FindDefinition(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001F5990->count; i++) {
        if (D_001F5990->definitions[i].id == id)
            return &D_001F5990->definitions[i];
    }
    return 0;
}

inline Moby *Create(unsigned int id, Moby *parent)
{
    Definition *definition = FindDefinition(id);

    if (definition == 0)
        return 0;
    return func_076150(definition, id, parent, 0xFF);
}

inline Cell *TurretCell(const Turret *turret)
{
    return &D_0021C478[turret->pool].cells[turret->index];
}

inline void Hide(const Turret *turret)
{
    if (turret->index != 0xFFFF)
        TurretCell(turret)->flags |= 8;
}

inline void Show(const Turret *turret)
{
    if (turret->index != 0xFFFF)
        TurretCell(turret)->flags &= ~8;
}

inline void Remove(Moby **moby)
{
    if (*moby) {
        func_076268(*moby, 1);
        *moby = 0;
    }
}

inline float Blend(float from, float to, float part)
{
    return (to - from) * part + from;
}

void func_180130(Moby *moby)
{
    TurretData *data = moby->data;
    Turret *turret = moby->turret;

    if (moby->state >= 2)
        data->time += 0.033333335f;
    data->clock += 0.033333335f;
    func_181FA0(moby);
    func_181EB8(moby);
    if (data->age < 200)
        data->age++;
    if (moby->id == 3529758208.0f && moby->state < 5 && moby->state >= 2) {
        unsigned int i;

        for (i = 0; i < 2; i++)
            func_016B60((unsigned char)D_00211C50[i], 0);
    }
    switch (moby->state) {
    case 0: {
        Vec4 hero;
        Vec4 delta;

        func_018B30(&hero);
        Subtract(&delta, &hero, &moby->matrix.position);
        if (Dot(&delta, &delta) <= 25.0f && !func_067940(&D_00221EC0)) {
            func_0AFCD0(0, func_128B80(0x1E5), 0, 0);
            if (func_080E00(2) & 0x1000)
                func_1816C0(moby, 1);
        }
        break;
    }
    case 1:
        moby->timer += 0.033333335f;
        func_0A07D0(0, 0xFF000000, 0x20, 0x20, 3, 0);
        if (moby->timer > D_001F774C + 0.5f) {
            func_181958(moby, 0, 0);
            func_080C60(16);
            func_1816C0(moby, 2);
        } else if (func_0A0808(0)) {
            if (data->seat == 0) {
                D_00221EC0.wanted = D_00221EC0.action = 0x26;
                turret->share = D_00221EC0.health / 6.0f;
                func_0227D8();
                func_003170(0.0f, &moby->matrix.position, 1);
                data->seat = Create(0x370B4473, moby);
            }
            func_181958(moby, 1, 0);
        }
        break;
    case 2: {
        int buttons;

        func_1827A0(moby);
        func_181B30(moby);
        func_181958(moby, 0, 0);
        moby->timer += 0.033333335f;
        if (data->time > data->limit) {
            func_1816C0(moby, 5);
            break;
        }
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
            if (data->time >= 38.0f)
                func_0AE478(D_00211A38, -0x2C, 0xFFFFFFFF);
        } while (0);
        buttons = func_080E00(16);
        if ((buttons & 0x2000) && data->ready) {
            func_1816C0(moby, 3);
        } else if (buttons & 0x4000) {
            func_1816C0(moby, 4);
            func_003170(0.0f, &moby->matrix.position, 1);
        } else {
            func_181A78(moby);
        }
        break;
    }
    case 3:
        func_1827A0(moby);
        func_181958(moby, 0, 0);
        if (func_076688(moby) >= 0.06666667f && data->ready) {
            data->ready = 0;
            if (data->selected != -1) {
                Matrix beam;
                Moby *target = data->targets[data->selected];

                AimBeam(&beam, &data->left, &target->matrix.position, &D_00206D08);
                CloseMatrix(&beam);
                func_183E20(&beam, target, &data->left, &target->matrix.position);
                AimBeam(&beam, &data->right, &target->matrix.position, &D_00206D08);
                CloseMatrix(&beam);
                func_183E20(&beam, target, &data->right, &target->matrix.position);
                func_1B0848(target);
                data->selected = -1;
            } else {
                Segment shot;
                Contact contact;
                Vec3 direction;
                Matrix beam;
                float distance;

                Copy(&shot.start, &moby->matrix.position);
                shot.start.y += 1.0f;
                Scale(&shot.delta, &moby->matrix.forward, 30.0f);
                Add(&shot.end, &shot.start, &shot.delta);
                Scale(&direction, &shot.delta, 0.033333335f);
                Hide(turret);
                if (func_01F4E0(30.0f, &distance, &contact, &shot.start, &direction, 0x828, 0, 0)) {
                    Scale(&direction, &direction, distance);
                    Add(&shot.end, &shot.start, &direction);
                    func_1832D0(moby, &shot.end, &contact.normal);
                }
                Show(turret);
                AimBeam(&beam, &data->left, &shot.end, &D_00206D08);
                CloseMatrix(&beam);
                func_183E20(&beam, 0, &data->left, &shot.end);
                AimBeam(&beam, &data->right, &shot.end, &D_00206D08);
                CloseMatrix(&beam);
                func_183E20(&beam, 0, &data->right, &shot.end);
            }
        }
        if (func_080E00(16) & 0x4000) {
            data->ready = 1;
            func_1816C0(moby, 4);
            func_003170(0.0f, &moby->matrix.position, 1);
        } else if (func_0766B0(moby, 0)) {
            data->ready = 1;
            func_1816C0(moby, 2);
        } else {
            func_181A78(moby);
        }
        break;
    case 4:
        if (func_080E00(16) & 0x4000) {
            moby->phase = !moby->phase;
            moby->timer = 1.0f - moby->timer;
        }
        func_1827A0(moby);
        func_003170(0.0f, &moby->matrix.position, 1);
        func_181958(moby, 0, 0);
        func_181A78(moby);
        moby->timer += 0.06666667f;
        if (moby->timer > 1.0f) {
            func_1816C0(moby, 2);
        } else {
            float from = data->height;
            float to = data->height + 1.5f;

            if (moby->phase == 0) {
                from = to;
                to = data->height;
            }
            moby->matrix.position.y = Blend(from, to, moby->timer);
        }
        break;
    case 5:
        if (moby->phase == 0) {
            func_181958(moby, 0, 0);
            moby->timer += 0.033333335f;
            if (moby->timer >= 1.5f) {
                Moby *view = data->view;

                func_17DE20(view);
                Copy(&D_00383948.position, &view->matrix.position);
                AddScaled(&D_00383948.position, &view->matrix.forward, 6.0f);
                Subtract(&D_00383948.forward, &view->matrix.position, &D_00383948.position);
                MakeBasis(&D_00383948, &D_00206D08);
                CloseMatrix(&D_00383948);
                moby->phase = 1;
                moby->timer = 0.0f;
            }
        } else if (moby->phase == 1) {
            func_038640(1);
            func_038698(1);
            func_0385E8(1);
            moby->timer += 0.033333335f;
            func_001088(0, (void *)func_001370, &D_00383948);
            if (moby->timer >= 1.5f) {
                moby->timer = 0.0f;
                moby->phase = 2;
            }
        } else if (moby->phase == 2) {
            moby->timer += 0.033333335f;
            func_0A07D0(0, 0xFF000000, 0x20, 0x20, 3, 0);
            if (func_0A0808(0)) {
                func_001088(0, (void *)func_003008, 0);
                func_003970(1, 1.0f, 3);
                func_003998(1, 1.0f, 3);
                func_0039C8(1, 1.0f, 3);
                func_0039F0(1, 3, 1.0f);
                Remove(&data->seat);
                moby->flags |= 0x800;
                D_00221EC0.wanted = 0;
                func_076738(D_00221EC0.body, 0.0f, 0);
                func_080C60(2);
            }
            if (moby->timer >= D_001F774C)
                moby->flags |= 0x10;
        }
        break;
    case 6:
        moby->timer += 0.033333335f;
        if (moby->timer >= 2.0f) {
            unsigned int i;

            for (i = 0; i < 8; i++)
                Remove(&data->targets[i]);
            Remove(&data->seat);
            func_182760(moby);
            func_1816C0(moby, 0);
            func_038640(1);
            func_038698(1);
            func_0385E8(1);
        }
        break;
    }
}
