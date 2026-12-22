/* RAC5 role
 * Symbol: func_127C58
 * Name: UpdateDebrisPieces
 * Kind: descriptive
 * Subsystem: Giant Clank / Debris
 * Confidence: medium
 * Behavior: Ages every debris piece of the object's groups by one tick and
 *   turns it by its own spin matrix and rotation pairs. Between ticks 90 and
 *   180 a piece follows an eased curve from its start point to a fixed point
 *   on the object; after that it moves on to the level's collector position
 *   while its scale eases to a stored end value. A piece that has arrived is
 *   replaced by the last piece of the group and the group's count is lowered.
 * Evidence: The curve weights are those of a quadratic Bezier through three
 *   stored points, and the end point comes from func_0EABF0 applied to
 *   D_002F3D98 and D_00170D30. The timer is held at 180 while the level state
 *   in D_002A8B58 is 2, and func_0F5268 is called at the changeover; what the
 *   pieces represent is still unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x127C58, LEVEL_21.REL + 0x127C58; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x127C58 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    V3 rows[3];
} Mat3;

typedef struct {
    float timer;
    float scale;
    V3 start;
    V3 control;
    Mat3 rotation;
    V3 position;
    Mat3 spin;
    float turns[12];
} Piece;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    Piece *pieces;
    int count;
} Group;

typedef struct {
    float rows[40];
} TurnTable;

typedef struct {
    char pad00[8];
    float end_scale;
    int kind;
} Settings;

typedef struct {
    char pad00[8];
    Group *groups;
    char pad0C[0xD8];
    Settings *settings;
} Machine;

typedef struct {
    char pad00[0x44040];
    int state;
    char pad44044[0xC];
    V3 collector;
} Level;

extern Level D_002A8B58;
extern float D_002F3D98[];
extern float D_00170D30[];
extern TurnTable D_0015B5A0[];

extern void func_0EABF0(float *out, float *matrix, float *point);
extern void func_0F5268(void);
extern void func_0E9E40(Mat3 *out, Mat3 *a, Mat3 *b);
extern void func_0D0450(float *v, float *src, int n);
extern void func_127C50(void);

static __inline__ float Ease(float t)
{
    float rest;

    if (t < 0.5f)
        return 2.0f * t * t;
    rest = 1.0f - t;
    return 1.0f - 2.0f * rest * rest;
}

static __inline__ void Curve(V3 *out, V3 *a, V3 *b, V3 *c, float t)
{
    float u = 1.0f - t;

    out->x = a->x * (u * u) + 2.0f * b->x * u * t + c->x * (t * t);
    out->y = a->y * (u * u) + 2.0f * b->y * u * t + c->y * (t * t);
    out->z = a->z * (u * u) + 2.0f * b->z * u * t + c->z * (t * t);
}

static __inline__ void Lerp(V3 *out, V3 *a, V3 *b, float t)
{
    float u = 1.0f - t;

    out->x = a->x * u + b->x * t;
    out->y = a->y * u + b->y * t;
    out->z = a->z * u + b->z * t;
}

void func_127C58(Machine *machine)
{
    Settings *settings = machine->settings;
    V3 mouth;
    Group *group;

    func_0EABF0(&mouth.x, D_002F3D98, D_00170D30);
    for (group = machine->groups; group != 0; group = group->next) {
        Piece *piece = group->pieces;
        Piece *end = piece + group->count;

        do {
            float timer = piece->timer + 1.0f;

            if (!(timer < 90.0f)) {
                if (timer < 180.0f) {
                    Curve(&piece->position, &piece->start, &piece->control, &mouth, Ease((timer - 90.0f) * 0.011111111f));
                } else {
                    float part;
                    float eased;

                    if (piece->timer < 180.0f)
                        func_0F5268();
                    if (D_002A8B58.state == 2)
                        timer = 180.0f;
                    part = (timer - 180.0f) * 0.044444446f;
                    if (part >= 1.0f)
                        goto arrived;
                    eased = Ease(part);
                    piece->scale = (1.0f - settings->end_scale) * eased + settings->end_scale;
                    Lerp(&piece->position, &mouth, &D_002A8B58.collector, eased);
                }
            }
            piece->timer = timer;
            func_0E9E40(&piece->rotation, &piece->spin, &piece->rotation);
            func_0D0450(piece->turns, D_0015B5A0[settings->kind].rows, 2);
            piece++;
            continue;
        arrived:
            ((void (*)(Piece *piece))func_127C50)(piece);
            end--;
            *piece = *end;
        } while (piece != end);
        group->count = end - group->pieces;
    }
}
