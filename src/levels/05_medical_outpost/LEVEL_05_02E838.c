/* RAC5 role
 * Symbol: func_02E838
 * Name: BuildPathSegments
 * Kind: descriptive
 * Subsystem: Paths / Segment tables
 * Confidence: high
 * Behavior: Prepares the segment table of a pair of paths. It returns 0 when
 *   one path is missing, when the point counts differ, or when the table is
 *   too small. Otherwise it stores, for every segment, the horizontal unit
 *   direction of the left and of the right path and the offset between the two
 *   paths at the first point, then finds the start segment for the position at
 *   0x30 of the object, sets the mode byte to 2 and returns 1.
 * Evidence: The paths are at 0x18 and 0x1C of the first argument, the table
 *   address is kept at 0x28, and func_02F620 returns the segment index for a
 *   position, stored at 0x2C. Which side is left is a guess.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x02E838; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x02E838 */
typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[4];
    Vec4 *points_04;
    char pad_08[0xC];
    unsigned short count_14;
} Path;

typedef struct {
    Vec2 left_00;
    Vec2 right_08;
    Vec2 across_10;
} Segment;

typedef struct {
    char pad_00[0x18];
    Path *left_18;
    Path *right_1C;
    char pad_20[8];
    Segment *segments_28;
    unsigned char index_2C;
    char pad_2D;
    unsigned char mode_2E;
} PathPair;

typedef struct {
    char pad_00[0x30];
    float pos_30[3];
} Obj;

extern float sqrtf(float x);
extern unsigned char func_02F620(PathPair *pair, float *pos, unsigned char index);

static __inline__ void Sub2(Vec2 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static __inline__ float Normalize2(Vec2 *v)
{
    float one = 1.0f;
    float sq = v->x * v->x + v->z * v->z;
    float len;
    float result;

    if (sq < 2.3841858e-07f) {
        result = 0.0f;
    } else {
        len = sqrtf(sq);
        sq = one / len;
        v->x = sq * v->x;
        v->z = sq * v->z;
        result = len;
    }
    return result;
}

int func_02E838(PathPair *pair, Obj *o, Segment *segments, unsigned char count)
{
    Path *left;
    Path *right;
    unsigned int i;

    pair->segments_28 = segments;
    left = pair->left_18;
    if (left == 0) {
        return 0;
    }
    right = pair->right_1C;
    if (right == 0) {
        return 0;
    }
    if (left->count_14 != right->count_14) {
        return 0;
    }
    if (count + 1u < left->count_14) {
        return 0;
    }
    for (i = 0; i < left->count_14 - 1u; i++) {
        Segment *s = &segments[i];

        Sub2(&s->across_10, &right->points_04[i], &left->points_04[i]);
        Sub2(&s->left_00, &left->points_04[i + 1], &left->points_04[i]);
        Normalize2(&s->left_00);
        Sub2(&s->right_08, &right->points_04[i + 1], &right->points_04[i]);
        Normalize2(&s->right_08);
    }
    pair->index_2C = func_02F620(pair, o->pos_30, pair->index_2C);
    pair->mode_2E = 2;
    return 1;
}
