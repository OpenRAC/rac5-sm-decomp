/* LEVEL_01 0x15DBA8. Spawns up to four children and gives each a
   randomized launch vector. The pinned link gives 736 of 760 bytes,
   with 179 differing words from +0 here and 181 in LEVEL_16.
   Reopen with the table lookup and stack vector lifetimes, then
   verify both local bindings and the rand, cosf and sinf call sites. */

typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    Vec3 vector;
    float xyz[3];
} Point;

typedef struct {
    Point point;
    float w;
} Row;

typedef struct {
    Row row[4];
} Matrix;

typedef struct {
    char reserved[0x24];
    unsigned int key;
    char reserved_28[0x1c];
} ClassEntry;

typedef struct {
    char reserved[0x34];
    ClassEntry *entries;
    unsigned int count;
} ClassTable;

typedef struct {
    char reserved[0x24];
    Vec3 previous_position;
    float scale;
} ChildState;

typedef struct {
    Matrix matrix;
    char reserved_40[0x18];
    ChildState *state;
} LevelObject;

typedef struct {
    float x, z;
} HorizontalScale;

typedef struct {
    float minimum;
    float maximum;
} LaunchTuning;

extern ClassTable *D_00206D90;
extern int D_002074AC;
extern char D_003939F8[];
extern char D_0021EE00[];
extern const unsigned int D_0021ED40[4];
extern const Vec3 D_0021ED50[4];
extern const HorizontalScale D_0021ED80[4];
extern const LaunchTuning D_0021EDE8;

extern void func_0E75F8(float *position, void *effect);
extern void func_109E18(int, const Vec3 *, void *);
extern LevelObject *func_07C558(ClassEntry *, unsigned int, const Matrix *, int);
extern void func_125E78(Vec3 *, const Matrix *, const Vec3 *);
extern void func_125D40(Vec3 *, const Matrix *, const Vec3 *);
extern void func_1CFC20(LevelObject *, ChildState *, const LaunchTuning *,
                        const Vec3 *, signed char);
extern int rand(void);
extern float cosf(float);
extern float sinf(float);

static __inline__ ClassEntry *find_class(unsigned int key)
{
    ClassTable *table = D_00206D90;
    unsigned int index;

    for (index = 0; index < table->count; ++index) {
        if (table->entries[index].key == key)
            return &table->entries[index];
    }
    return 0;
}

static __inline__ void scale_basis_row(Row *row, float scale)
{
    row->point.vector.x *= scale;
    row->point.vector.y *= scale;
    row->point.vector.z *= scale;
}

void func_15DBA8(LevelObject *object, float scale)
{
    Point *position = &object->matrix.row[3].point;
    Vec3 effect_position;
    unsigned int slot;

    func_0E75F8(position->xyz, D_0021EE00);
    effect_position.x = position->vector.x;
    effect_position.y = position->vector.y + 0.5f;
    effect_position.z = position->vector.z;
    func_109E18(D_002074AC, &effect_position, D_003939F8);

    for (slot = 0; slot < 4; ++slot) {
        unsigned int key = D_0021ED40[slot];
        ClassEntry *entry = find_class(0x56138e38);
        LevelObject *child = entry ? func_07C558(entry, key, &object->matrix, 0xff) : 0;
        if (child) {
            ChildState *state = child->state;
            Vec3 velocity;
            float angle;
            float horizontal;

            func_125E78(&child->matrix.row[3].point.vector, &object->matrix,
                        &D_0021ED50[slot]);
            angle = (float)rand() * (1.0f / 2147483648.0f) * 0.2617994f + 0.7853982f;
            horizontal = cosf(angle);
            velocity.x = horizontal * D_0021ED80[slot].x;
            velocity.z = horizontal * D_0021ED80[slot].z;
            velocity.y = sinf(angle);
            func_125D40(&velocity, &object->matrix, &velocity);

            state->scale = scale;
            scale_basis_row(&child->matrix.row[0], scale);
            scale_basis_row(&child->matrix.row[1], scale);
            scale_basis_row(&child->matrix.row[2], scale);
            func_1CFC20(child, state, &D_0021EDE8, &velocity, -1);
            state->previous_position.x = -1000000.0f;
            state->previous_position.z = -1000000.0f;
            state->previous_position.y = -1000000.0f;
        }
    }
}
