/* RAC5 role
 * Symbol: func_02F4B0
 * Name: ComputePathLimits
 * Kind: descriptive
 * Subsystem: Vector math / Bounds
 * Confidence: high
 * Behavior: Computes the flat bounds of two parallel point lists. It starts
 *   both corners at the first point of the left list, widens them with
 *   func_117080 over every point of the left and right lists up to the point
 *   count of the left one, and writes the smallest x, smallest z, largest x
 *   and largest z to the output. Returns nothing.
 * Evidence: func_117080 is the accepted routine that widens a minimum and a
 *   maximum corner by one point. The Sprout activate callback at
 *   LEVEL_02:0x1D0E38 calls this function with its settings and passes the
 *   four numbers to the routine that limits its start point. That the two
 *   lists are the sides of a path is an inference.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x02F4B0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x02F4B0 */
typedef struct {
    int pad_00;
    float (*points)[4];
    int pad_08[3];
    unsigned short count;
} Path;

typedef struct {
    char pad_00[0x18];
    Path *left;
    Path *right;
} Config;

extern void func_117080(float *minimum, float *maximum, const float *point);

static inline void Copy(float *to, const float *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

static inline void Extend(float *minimum, float *maximum, const Path *path, unsigned int index)
{
    func_117080(minimum, maximum, path->points[index]);
}

void func_02F4B0(float *limits, Config *config)
{
    float low[4];
    float high[4];
    float *minimum = low;
    Path *left = config->left;
    Path *right = config->right;
    unsigned int i;

    Copy(low, left->points[0]);
    Copy(high, left->points[0]);
    Extend(minimum, high, right, 0);
    for (i = 1; i < left->count; i++) {
        Extend(minimum, high, left, i);
        Extend(minimum, high, right, i);
    }
    limits[0] = low[0];
    limits[1] = low[2];
    limits[2] = high[0];
    limits[3] = high[2];
}
