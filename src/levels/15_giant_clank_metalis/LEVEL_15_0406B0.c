/* RAC5 role
 * Symbol: func_0406B0
 * Name: FindLedge
 * Kind: descriptive
 * Subsystem: Player / Ledge
 * Confidence: high
 * Behavior: Looks for a ledge that the player can grab. While a delay runs
 *   it only counts down, and it does nothing unless one bit of the player
 *   flags is set. A segment 1.6 units above the feet finds the wall, and one
 *   of five distance offsets is used in turn. Two points to the right and the
 *   left over the edge must have flat ground at the same height, the room
 *   above the player must be high enough, and the way to the edge must be
 *   free. Then it stores the facing, the offset, the height and the distance
 *   of the ledge, asks for state 0x18 and returns 1.
 * Evidence: Calls the ground probe func_01B958 with mask 0x2078 three times
 *   and the segment probe func_01BED8 three times. LEVEL_01_03EB20 calls it
 *   for the player, and LEVEL_01_04FC98 reads the stored height, offset and
 *   distance fields to start the climb.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0406B0, LEVEL_21.REL + 0x0406B0; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0406B0 */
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
    Vec3 normal;
    unsigned short flags;
    unsigned short material;
    void *surface;
    int kind;
} Hit;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
} Segment;

typedef struct {
    int value;
} Counter;

typedef struct {
    char pad_00[0xC];
    float floor;
} Bounds;

typedef struct {
    Vec4 right_00;
    char pad_10[0x20];
    Vec4 position_30;
    char pad_40[0xC2];
    short nextState_102;
    char pad_104[0xFC];
    Vec4 forward_200;
    char pad_210[0x750];
    long flags_960;
    char pad_968[0x274];
    Vec4 ledgeForward_BDC;
    Vec4 ledgeOffset_BEC;
    Vec4 ledgeRight_BFC;
    char pad_C0C[0x14];
    float ledgeHeight_C20;
    float ledgeDistance_C24;
    float delay_C28;
    char pad_C2C[0x18];
    void *ledgeSurface_C44;
} Player;

extern Counter D_0014942C;
extern float D_00162CD8[5];
extern Vec3 D_0016C608;
extern Bounds D_00177878;

extern float fabsf(float x);
extern float sqrtf(float x);
extern int func_01B958(float depth, float *distance, Hit *hit, const Vec4 *position, int mask, int value);
extern int func_01BED8(const Segment *segment, float *fraction, Hit *hit);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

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

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Multiply(Vec3 *out, float scale, const Vec3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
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

    if (!(square < 2.384185791015625e-07f)) {
        float length = Sqrt(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void PlaceCorners(Vec4 *right, Vec4 *left, const Vec4 *position, const Vec3 *side, const Vec3 *forward,
                                     float reach, Vec3 *sideOffset, Vec3 *forwardOffset)
{
    float x = position->x;
    float y = position->y;
    float z = position->z;

    right->w = position->w;
    left->w = position->w;
    Scale(sideOffset, side, 0.3f);
    Multiply(forwardOffset, reach, forward);
    right->x = x + sideOffset->x + forwardOffset->x;
    right->z = z + sideOffset->z + forwardOffset->z;
    left->x = x - sideOffset->x + forwardOffset->x;
    left->y = y - sideOffset->y + forwardOffset->y + 1.6f;
    left->z = z - sideOffset->z + forwardOffset->z;
    right->y = left->y;
}

static __inline__ void Raise(Vec4 *out, const Vec4 *v, float height)
{
    out->x = v->x;
    out->y = v->y + height;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void MakeSegment(Segment *segment, const Vec3 *start, const Vec3 *end, const Vec3 *delta, float height)
{
    segment->start.x = start->x;
    segment->start.z = start->z;
    segment->start.y = height;
    segment->end.x = end->x;
    segment->end.z = end->z;
    segment->end.y = height;
    Copy3(&segment->delta, delta);
}

static __inline__ void MakeLevelSegment(Segment *segment, const Vec3 *start, const Vec3 *end, float height)
{
    segment->start.x = start->x;
    segment->start.z = start->z;
    segment->start.y = height;
    segment->end.x = end->x;
    segment->end.z = end->z;
    segment->end.y = height;
    Subtract(&segment->delta, &segment->end, &segment->start);
}

static __inline__ int ProbeGround(const Vec4 *position, float *distance, Hit *hit)
{
    return (unsigned char)func_01B958(position->y - D_00177878.floor, distance, hit, position, 0x2078, 0);
}

int func_0406B0(Player *p)
{
    Hit hit;
    Segment front;
    Vec3 side;
    Vec3 normal;
    Vec4 right;
    Vec4 left;
    Vec3 sideOffset;
    Vec3 forwardOffset;
    Vec4 above;
    Hit aboveHit;
    Segment wall;
    Vec4 offset;
    Segment gap;
    float fraction;
    float drop;
    float aboveDrop;
    float distance;
    float gapDistance;
    float reach;

    if (p->delay_C28 > 0.0f) {
        p->delay_C28 -= 1.0f;
        return 0;
    }
    if (!(p->flags_960 & (1L << 38)))
        return 0;
    p->ledgeSurface_C44 = 0;
    reach = 0.8f;
    Copy3(&front.start, (Vec3 *)&p->position_30);
    front.start.y += 1.6f;
    Scale(&front.delta, (Vec3 *)&p->forward_200, 1.8f);
    front.end.x = front.delta.x + front.start.x;
    front.end.y = front.start.y;
    front.end.z = front.delta.z + front.start.z;
    Copy3(&side, (Vec3 *)&p->right_00);
    if (func_01BED8(&front, &fraction, &hit)) {
        float length;
        float inverse;

        Copy3(&normal, &hit.normal);
        reach = fraction * 1.8f - D_00162CD8[D_0014942C.value];
        if (fabsf(normal.y) > 0.95f)
            return 0;
        normal.y = 0.0f;
        Cross(&side, &D_0016C608, &normal);
        length = Sqrt(side.x * side.x + side.y * side.y + side.z * side.z);
        inverse = 1.0f / length;
        side.x = inverse * side.x;
        side.y = inverse * side.y;
        side.z = inverse * side.z;
    } else {
        reach -= D_00162CD8[D_0014942C.value];
    }
    D_0014942C.value = (D_0014942C.value + 1) % 5;
    PlaceCorners(&right, &left, &p->position_30, &side, (Vec3 *)&p->forward_200, reach, &sideOffset, &forwardOffset);
    if (!ProbeGround(&right, &drop, &hit))
        return 0;
    if (hit.flags & 1)
        return 0;
    normal = hit.normal;
    if (fabsf(normal.y - 1.0f) >= 0.01f)
        return 0;
    if (drop >= 0.4f)
        return 0;
    if (ProbeGround(&left, &drop, &hit)) {
        if (hit.flags & 1)
            return 0;
        if (fabsf(left.y - right.y) >= 0.01f)
            return 0;
        normal = hit.normal;
        if (fabsf(normal.y - 1.0f) >= 0.01f)
            return 0;
        if (drop >= 0.4f)
            return 0;
        left.y -= drop;
    } else {
        return 0;
    }
    p->ledgeHeight_C20 = right.y - drop;
    Raise(&above, &p->position_30, 1.6f);
    if (ProbeGround(&above, &aboveDrop, &aboveHit)) {
        if (hit.flags & 1)
            return 0;
        if (p->ledgeHeight_C20 - (above.y - aboveDrop) < 1.75f)
            return 0;
    }
    Add(&forwardOffset, (Vec3 *)&p->position_30, (Vec3 *)&p->forward_200);
    MakeSegment(&wall, (Vec3 *)&p->position_30, &forwardOffset, (Vec3 *)&p->forward_200, p->ledgeHeight_C20 - 0.2f);
    if (!func_01BED8(&wall, &distance, &hit))
        return 0;
    if (distance <= 0.0001f)
        distance = 0.01f;
    offset.x = distance * wall.delta.x;
    offset.y = distance * wall.delta.y;
    offset.z = distance * wall.delta.z;
    Negate((Vec3 *)&p->ledgeForward_BDC, &hit.normal);
    if (fabsf(p->ledgeForward_BDC.y) >= 0.01f)
        return 0;
    MakeLevelSegment(&gap, (Vec3 *)&p->position_30, (Vec3 *)&left, left.y + 0.02f);
    if (func_01BED8(&gap, &gapDistance, 0))
        return 0;
    Cross((Vec3 *)&p->ledgeRight_BFC, &D_0016C608, (Vec3 *)&p->ledgeForward_BDC);
    Normalize((Vec3 *)&p->ledgeRight_BFC);
    p->nextState_102 = 0x18;
    p->ledgeDistance_C24 = distance;
    Copy4(&p->ledgeOffset_BEC, &offset);
    if (hit.kind == 2)
        p->ledgeSurface_C44 = hit.surface;
    else
        p->ledgeSurface_C44 = 0;
    return 1;
}
