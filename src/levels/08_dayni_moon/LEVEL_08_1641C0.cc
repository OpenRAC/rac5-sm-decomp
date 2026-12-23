/* RAC5 role
 * Symbol: func_1641C0
 * Name: InitFallingPiece
 * Kind: inferred
 * Subsystem: Effects / Debris
 * Confidence: medium
 * Behavior: Sets up a record with a facing direction in the ground plane,
 *   given by its x and z parts. It stores two axes derived from that direction
 *   and the direction itself, a random value from the range -1 to 1, a random
 *   number below 352 and the next number of a counter. It also stores the cell
 *   of a grid in which the position of the record lies, limited to the grid
 *   size.
 * Evidence: func_1383C8 derives the two axes from the direction and two
 *   reference vectors, and rand supplies both random values. The cell comes
 *   from the origin and the cell counts in D_003E0EA8 with a cell size of 16.
 *   What the record stands for is not identified; that it is a falling piece
 *   is an assumption.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1641C0; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1641C0 */
extern "C" {

struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
};

typedef struct Piece151D40 {
    short h_00;
    char pad_02[2];
    Vec3 v_04;
    Vec3 v_10;
    Vec3 v_1C;
    Vec3 v_28;
    char pad_34[0x48 - 0x34];
    float f_48;
    unsigned int w_4C;
    int w_50;
    int w_54;
    int w_58;
} Piece151D40;

typedef struct Grid151D40 {
    char pad_00[0x240];
    int w_240;
    char pad_244[0x1CA0 - 0x244];
    int w_1CA0;
    int w_1CA4;
    char pad_1CA8[4];
    Vec3 v_1CAC;
} Grid151D40;

extern Grid151D40 D_003E0EA8;
extern int rand(void);
extern float floorf(float x);
extern void func_1383C8(Vec3 *o1, Vec3 *o2, Vec3 *fwd, Vec3 *up, Vec3 *alt);

static inline void Copy3(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline int Min(int a, int b)
{
    return a < b ? a : b;
}

static inline int Max(int a, int b)
{
    return a > b ? a : b;
}

void func_1641C0(Piece151D40 *o, Vec3 *up, Vec3 *alt, float x, float z)
{
    o->h_00 = 2;

    Vec3 dir = { { { x, 0.0f, z } } };
    func_1383C8(&o->v_04, &o->v_10, &dir, up, alt);
    Copy3(&o->v_1C, &dir);
    o->f_48 = floorf((float)rand() * 4.6566129e-10f + 0.5f) * 2.0f - 1.0f;
    o->w_4C = (unsigned int)rand() % 352;
    o->w_58 = D_003E0EA8.w_240++;

    int cx = (int)((o->v_28.x - D_003E0EA8.v_1CAC.x) * 0.0625f);
    int cz = (int)((o->v_28.z - D_003E0EA8.v_1CAC.z) * 0.0625f);
    o->w_50 = Max(0, Min(cx, D_003E0EA8.w_1CA0 - 1));
    o->w_54 = Max(0, Min(cz, D_003E0EA8.w_1CA4 - 1));
}
}
