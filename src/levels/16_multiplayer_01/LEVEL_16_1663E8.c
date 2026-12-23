/* RAC5 role
 * Symbol: func_1663E8
 * Name: DropPowerCell
 * Kind: descriptive
 * Subsystem: Multiplayer / Power cell
 * Confidence: medium
 * Behavior: Releases a power cell from the player who carries it. The cell
 *   takes the direction of the player times 30 as its horizontal velocity and
 *   spins around the axis across the up vector and that velocity. The carrier
 *   link of the player is released, both message slots show that the blue or
 *   the red cell was dropped, and the cell is set upright again. Without a
 *   player it only spins around the up vector. In both cases the spin is
 *   reset, the state byte becomes 5, the matrix is scaled by two and the
 *   holder is cleared.
 * Evidence: Called by LEVEL_16:0x1673D0 with the cell and its holder; the
 *   callbacks of the class PowerCell stand in the same file. The texts passed
 *   to func_0A7F48 are mp26_blue_dropped and mp25_red_dropped, D_001CCD48 is
 *   the up vector, D_001D65D8 a diagonal matrix of 2 and func_1040F8 the body
 *   named VEC_MultiplyMatrix4By3. BounceThrownBody uses the same velocity,
 *   axis and spin fields.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1663E8; one complete USA placement
 */

/* LEVEL_16.REL:0x1663E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 axis;
    float w;
} Row;

typedef struct {
    Vec3 row[3];
} Matrix3;

typedef struct {
    char pad00[0xFC];
    int team;
    char pad100[0x198];
    Vec3 throw_direction;
} Player;

typedef struct {
    Player *holder;
    Vec3 velocity;
    Vec3 spin_axis;
    float spin;
} Body;

typedef struct {
    Row right;
    Row up;
    Row forward;
    char pad30[0x15];
    unsigned char state;
    char pad46[0x12];
    Body *body;
    char pad5C[8];
    int flags;
    char pad68[8];
    int timer;
} Cell;

extern Vec3 D_001CCD48;
extern const Matrix3 D_001D65D8;
extern char D_001D6600[];
extern char D_001D6618[];

extern float sqrtf(float x);

extern void func_038148(Player *holder);
extern void func_1172B8(Player *player);
extern void func_0A7F48(int index, char *text, int message);
extern void func_1040F8(Cell *out, Cell *cell, Matrix3 *matrix);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.3841858e-7f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Show(int index, char *text, int message)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
        func_0A7F48(index, text, message);
    } while (0);
}

void func_1663E8(Cell *cell, Player *player)
{
    Body *body = cell->body;
    Matrix3 matrix;
    int i;

    if (player != 0) {
        Scale(&body->velocity, &player->throw_direction, 30.0f);
        body->velocity.y = 0.0f;
        Cross(&body->spin_axis, &D_001CCD48, &body->velocity);
        Normalize(&body->spin_axis);
        func_038148(body->holder);
        func_1172B8(player);
        for (i = 0; i < 2; i++) {
            if (player->team != 0)
                Show(i, D_001D6600, 0x684);
            else
                Show(i, D_001D6618, 0x683);
        }
        Normalize(&cell->forward.axis);
        Cross(&cell->right.axis, &cell->up.axis, &cell->forward.axis);
        cell->right.w = 0.0f;
        Normalize(&cell->right.axis);
        Cross(&cell->up.axis, &cell->forward.axis, &cell->right.axis);
        cell->up.w = 0.0f;
    } else {
        Copy(&body->spin_axis, &D_001CCD48);
    }
    body->spin = 0.0f;
    cell->state = 5;
    cell->timer = 0;
    cell->flags &= ~0x20;
    matrix = D_001D65D8;
    func_1040F8(cell, cell, &matrix);
    body->holder = 0;
}
