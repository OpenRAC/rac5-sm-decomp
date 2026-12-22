/* RAC5 role
 * Symbol: func_0F87B8
 * Name: UpdateScriptedDebris
 * Kind: descriptive
 * Subsystem: Giant Clank / Debris
 * Confidence: medium
 * Behavior: Moves the pieces of a debris emitter along scripted paths. For
 *   every piece it checks the frame range of its path and its age, turns the
 *   path matrix by an angle that grows with time, places the piece on a
 *   straight line that scrolls with the world and writes its scaled matrix.
 *   Live pieces are filed as records in the position grid or, when large, in
 *   the global list; a destroyed piece awards its score once and starts the
 *   part emitters. Finished pieces are removed by moving the last piece into
 *   their place.
 * Evidence: func_130100 evaluates the time curve of the level state
 *   D_002A8B58, func_0ED038 turns the three path vectors around an axis, and
 *   the grid insertion matches LEVEL_15:131CB0. func_0F6E90 with func_0F7178
 *   is the award call used by other destroyed objects, and func_11D5D0 throws
 *   debris from each part emitter.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F87B8, LEVEL_21.REL + 0x0F87B8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F87B8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 left;
    Vec3 up;
    Vec3 front;
    Vec3 pos;
} Matrix;

typedef struct {
    Vec3 pos;
    float radius;
    int kind;
    void *source;
} Record;

typedef struct {
    Record *records;
    int count;
} Cell;

typedef struct {
    Vec3 axis_x;
    Vec3 axis_y;
    Vec3 normal;
    char pad24[0x30];
    Vec3 scroll;
    char pad60[0x98];
    Cell *cells;
} Grid;

typedef struct {
    char pad00[0x78];
    Grid grid;
    Record *records;
    int record_count;
} Lighting;

typedef struct {
    int index;
    float t;
} Query;

typedef struct {
    char pad00[4];
    char curve[0xC];
    Query query;
} Level;

typedef struct {
    char pad00[0xC];
    Matrix matrix;
    char pad3C[4];
    float speed;
    float spin;
    float angle;
    float size;
    Vec3 axis;
    char pad5C[4];
    int first;
    int last;
    float start;
    char pad6C[4];
    int number;
} Path;

typedef struct {
    Matrix matrix;
    Vec3 drift;
    Path *path;
    float born;
    float health;
    float radius;
    char pad4C[4];
    int link;
} Piece;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    Piece *pieces;
    int count;
} Group;

typedef struct Emitter {
    char pad00[8];
    Group *groups;
    char pad0C[0xE0];
    struct Emitter *parts;
    int part_count;
    char padF4[0x24];
} Emitter;

#define GRID_MIN_X -96.0f
#define GRID_MIN_Y -48.0f

extern Level D_002A8B58;
extern Lighting D_002F3D20;

extern float cosf(float);
extern float sqrtf(float);
extern float floorf(float);
extern float func_130100(void *curve, Query *query);
extern void func_0F87B0(void);
extern void func_0ED038(Vec3 *out_left, Vec3 *out_up, Vec3 *out_front, const Vec3 *left, const Vec3 *up, const Vec3 *front, float x, float y, float z, float s, float c);
extern void func_0ECD00(Matrix *out, void *unused, Matrix *in, float x, float y, float z);
extern int func_0F7178(int number);
extern void func_0F6E90(int index, int number, Vec3 *pos, float radius);
extern void *func_11D5D0(Emitter *emitter, Matrix *matrix, float scale, int kind);

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Add(Vec3 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

static inline void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = Sqrt(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

static inline void Rotate(Matrix *out, const Matrix *in, const Vec3 *axis, float angle)
{
    float c;
    float s;

    SinCos(angle, &s, &c);
    func_0ED038(&out->left, &out->up, &out->front, &in->left, &in->up, &in->front, axis->x, axis->y, axis->z, s, c);
    Copy(&out->pos, &in->pos);
}

static inline void Store(Record *record, const Vec3 *pos, void *source, float radius, int kind)
{
    record->pos = *pos;
    record->radius = radius;
    record->kind = kind;
    record->source = source;
}

static inline void AddToGrid(const Vec3 *pos, void *source, float radius, int kind)
{
    int x = (int)((Dot(pos, &D_002F3D20.grid.axis_x) - GRID_MIN_X) * 0.0833333358168602f);
    int y = (int)((Dot(pos, &D_002F3D20.grid.axis_y) - GRID_MIN_Y) * 0.0833333358168602f);
    Cell *cell;

    if ((x < 0 || x >= 16) | (y < 0) | (y >= 8))
        return;
    cell = &D_002F3D20.grid.cells[y * 16 + x];
    if (cell->count < 64) {
        Store(&cell->records[cell->count], pos, source, radius, kind);
        cell->count++;
    }
}

static inline void AddToList(const Vec3 *pos, void *source, float radius, int kind)
{
    if (D_002F3D20.record_count < 256) {
        Store(&D_002F3D20.records[D_002F3D20.record_count], pos, source, radius, kind);
        D_002F3D20.record_count++;
    }
}

static inline int IsTrue(unsigned char test)
{
    return test;
}

void func_0F87B8(Emitter *emitter)
{
    int frame = D_002A8B58.query.index;
    float now = func_130100(D_002A8B58.curve, &D_002A8B58.query);
    Group *group;

    for (group = emitter->groups; group != 0; group = group->next) {
        Piece *piece = group->pieces;
        Piece *end = piece + group->count;

        do {
            Path *path = piece->path;
            Vec3 *pos;
            Matrix matrix;
            Emitter *part;
            Emitter *part_end;
            float age;
            float angle;
            float turn;
            float distance;
            float size;

            if (frame < path->first || path->last < frame)
                goto remove;
            age = now - path->start;
            if (age >= 0.0f && now - piece->born > 60.0f)
                goto remove;
            pos = &piece->matrix.pos;
            angle = path->angle + path->spin * age;
            distance = path->speed * age;
            turn = WrapAngle(angle);
            size = path->size;
            Add(&piece->drift, &D_002F3D20.grid.scroll);
            Rotate(&matrix, &path->matrix, &path->axis, turn);
            AddScaled(&matrix.pos, &piece->drift, &path->matrix.front, distance);
            func_0ECD00(&piece->matrix, 0, &matrix, size, size, size);
            if (piece->health <= 0.0f) {
                if (piece->health == 0.0f)
                    func_0F6E90(7, func_0F7178(path->number), &piece->matrix.pos, piece->radius);
            } else {
                if (IsTrue(piece->radius < 6.0f))
                    AddToGrid(pos, &piece->link, piece->radius, 18);
                else
                    AddToList(pos, &piece->link, piece->radius, 18);
                piece++;
                continue;
            }
            part = emitter->parts;
            part_end = part + emitter->part_count;
            for (; part != part_end; part++)
                func_11D5D0(part, &matrix, size, -1);
        remove:
            ((void (*)(Piece *piece))func_0F87B0)(piece);
            end--;
            if (piece != end)
                *piece = *end;
        } while (piece != end);
        group->count = end - group->pieces;
    }
}
