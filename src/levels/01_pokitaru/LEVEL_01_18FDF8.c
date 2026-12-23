/* RAC5 role
 * Symbol: func_18FDF8
 * Name: PushAwayFromNeighbor
 * Kind: inferred
 * Subsystem: Objects / Track movement
 * Confidence: medium
 * Behavior: Looks through the twelve slots of the holder chosen by the state
 *   byte at +0x4F8 for an object whose squared horizontal distance is below
 *   the limit. For the first one it computes the point 2.5 units away from
 *   that object in the direction of the caller, limits the point to the
 *   current track segment, hands it to func_032020 together with the position
 *   of the object, and returns 1. It returns 0 when the byte is above 10, the
 *   holder is empty or no object is close enough.
 * Evidence: func_032890 clamps a position to a track segment and takes the
 *   same segment byte. The caller at LEVEL_01:0x18EF60 passes 4.0 or 6.25, the
 *   squares of 2.0 and 2.5, and maps the result to a state number. That
 *   func_032020 writes the position back to the object is inferred from its
 *   fourth argument.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18FDF8; one complete USA placement
 */

/* LEVEL_01.REL:0x18FDF8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Neighbor;

typedef struct {
    Neighbor *object_00;
    char pad_04[0x18];
} Slot;

typedef struct {
    Slot slots[12];
} SlotList;

typedef struct {
    char pad_00[0x58];
    SlotList *list_58;
} Holder;

typedef struct {
    char pad_00[0x2C];
    unsigned char segment_2C;
    char pad_2D[0x37];
    Holder *holders_64[11];
} Track;

typedef struct {
    char pad_00[0x4F8];
    unsigned char holder_4F8;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0x18];
    Track *track_54;
    State *state_58;
} Object;

extern float sqrtf(float x);
extern void func_032890(Track *track, Vec3 *pos, unsigned char segment);
extern void func_032020(Track *track, Vec3 *pos, int segment, Vec3 *out);

static __inline__ float FlatDistance(Vec2 *delta, const Vec3 *a, const Vec3 *b)
{
    delta->x = a->x - b->x;
    delta->y = a->z - b->z;
    return delta->x * delta->x + delta->y * delta->y;
}

static __inline__ void AddFlat(Vec3 *out, const Vec3 *a, const Vec2 *delta, float k)
{
    out->x = a->x + delta->x * k;
    out->z = a->z + delta->y * k;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

int func_18FDF8(Object *o, float limit)
{
    Track *track = o->track_54;
    Holder *holder;
    Neighbor *other;
    Vec2 delta;
    Vec3 point;
    unsigned char i;
    float square;
    float length;
    float k;

    if (o->state_58->holder_4F8 <= 10) {
        holder = track->holders_64[o->state_58->holder_4F8];
        if (holder != 0) {
            for (i = 0; i < 12; i++) {
                other = holder->list_58->slots[i].object_00;
                if (other != 0) {
                    square = FlatDistance(&delta, &o->pos_30, &other->pos_30);
                    if (square >= limit)
                        continue;
                    length = Sqrt(square);
                    k = 2.5f / length - 1.0f;
                    AddFlat(&point, &o->pos_30, &delta, k);
                    func_032890(track, &point, track->segment_2C);
                    func_032020(track, &point, track->segment_2C, &o->pos_30);
                    return 1;
                }
            }
        }
    }
    return 0;
}
