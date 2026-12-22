/* RAC5 role
 * Symbol: func_1A0DE8
 * Name: SharkagatorFin_Update
 * Kind: descriptive
 * Subsystem: Moby / SharkagatorFin
 * Confidence: high
 * Behavior: Update callback of the Sharkagator fin. The fin steers toward
 *   the current point of a looped path with two springs, advances along its
 *   heading and takes the next point once it is within half a unit. Its
 *   direction vectors are rebuilt every frame with a sine sway. A state value
 *   then moves it up and down: 0 brings it to its swimming height, 1 waits, 2
 *   dives until one unit below the path point, 3 waits hidden; both waits last
 *   a random time from a range kept in the record of the fin.
 * Evidence: The class table binds this function as SharkagatorFin::update.
 *   The path is reached through the record at offset 0x54 of the moby; its
 *   points are four floats each and its count wraps the point index. The flag
 *   0x20 is set while the fin waits below and cleared afterwards.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1A0DE8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1A0DE8 */
typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Spring {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct Path {
    int pad_00;
    Vec4 *points;
    char pad_08[0xC];
    unsigned short count;
} Path;

typedef struct Fin {
    float turn_x;
    float pad_04;
    float turn_y;
    float pad_0C;
    Vec2 heading;
    Path *path;
    float rise;
    float rise_speed;
    float speed;
    float dive_min;
    float dive_max;
    float swim_min;
    float swim_max;
    float phase;
    float phase_rate;
    unsigned char point;
} Fin;

typedef struct Moby {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 pos;
    char pad_40[5];
    unsigned char state;
    char pad_46[0xE];
    Fin *fin;
    char pad_58[0xC];
    int flags;
    char pad_68[8];
    float timer;
    char pad_74[0xC];
} Moby;

extern float D_001DE61C;
extern Spring D_00213BC8;
extern Spring D_00213BD8;
extern Vec4 D_00206D88;

extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);

static __inline__ const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int MinInt(int a, int b)
{
    return *MinRef(&a, &b);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ void Approach(float *value, float target, float *speed, const Spring *spring)
{
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;
    int steps = MinInt((int)(D_001DE61C * 59.99880218505859f), 2);
    int i;

    for (i = 0; i < steps; i++) {
        float next = (target - *value) * stiffness - *speed * damping;

        *speed = next;
        if (next > limit)
            *speed = limit;
        else if (next < -limit)
            *speed = -limit;
        *value += *speed;
    }
}

static __inline__ void Scale2(Vec2 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
}

static __inline__ float Normalize2(Vec2 *v)
{
    float s = v->x * v->x + v->y * v->y;
    float length;
    float one = 1.0f;

    if (s < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(s);
    s = one / length;
    Scale2(v, s);
    return length;
}

static __inline__ void MoveFlat(Vec4 *position, const Vec2 *direction, float speed)
{
    position->x += direction->x * speed;
    position->z += direction->y * speed;
}

static __inline__ void SubFlat(Vec2 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void SetFlat(Vec4 *out, const Vec2 *direction)
{
    out->x = direction->x;
    out->z = direction->y;
}

static __inline__ void SetHeight(Vec4 *out, float y)
{
    out->y = y;
}

static __inline__ void ScaleFlat(Vec4 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

static __inline__ void Normalize3(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return;
    inverse = Sqrt(square);
    inverse = 1.0f / inverse;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

void func_1A0DE8(Moby *moby, float dt)
{
    Vec2 to;
    Fin *fin = moby->fin;
    Path *path = fin->path;
    float distance;

    SubFlat(&to, &path->points[fin->point], &moby->pos);
    distance = Normalize2(&to);
    Approach(&fin->heading.x, to.x, &fin->turn_x, &D_00213BC8);
    Approach(&fin->heading.y, to.y, &fin->turn_y, &D_00213BC8);
    Normalize2(&fin->heading);
    MoveFlat(&moby->pos, &fin->heading, fin->speed);
    if (distance <= 0.5f)
        fin->point = (fin->point + 1) % path->count;
    SetFlat(&moby->front, &fin->heading);
    SetHeight(&moby->front, sinf(fin->phase) * 0.12186934053897858f);
    ScaleFlat(&moby->front, sqrtf(1.0f - Square(moby->front.y)));
    fin->phase += fin->phase_rate;
    if (fin->phase > 6.2831854820251465f)
        fin->phase -= 6.2831854820251465f;
    Cross(&moby->right, &D_00206D88, &moby->front);
    moby->right.w = 0.0f;
    Normalize3(&moby->right);
    Cross(&moby->up, &moby->front, &moby->right);
    moby->up.w = 0.0f;
    switch (moby->state) {
    case 1:
        moby->timer -= dt;
        if (moby->timer <= 0.0f) {
            moby->front.y = 0.0f;
            moby->state = 2;
        }
        break;
    case 0:
        if (moby->pos.y - path->points[fin->point].y < -0.5f) {
            Approach(&fin->rise, 0.03333333507180214f, &fin->rise_speed, &D_00213BD8);
        } else {
            Approach(&fin->rise, 0.0f, &fin->rise_speed, &D_00213BD8);
            if (fin->rise <= 0.05f) {
                moby->state = 1;
                moby->timer = RandomFloat(fin->swim_min, fin->swim_max);
                fin->rise = 0.0f;
                fin->rise_speed = 0.0f;
            }
        }
        moby->pos.y += fin->rise;
        break;
    case 2:
        if (moby->pos.y - path->points[fin->point].y > -1.0f) {
            Approach(&fin->rise, -0.05000000447034836f, &fin->rise_speed, &D_00213BD8);
        } else {
            moby->state = 3;
            moby->timer = RandomFloat(fin->dive_min, fin->dive_max);
            moby->flags |= 0x20;
            fin->rise = 0.0f;
            fin->rise_speed = 0.0f;
        }
        moby->pos.y += fin->rise;
        break;
    case 3:
        moby->timer -= dt;
        if (moby->timer <= 0.0f) {
            moby->state = 0;
            moby->flags &= ~0x20;
        }
        break;
    }
}
