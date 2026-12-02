/* USA LEVEL_15.REL [0x0FCAE0, 0x0FCE04).
 * Isolated link with gnu-ee-trial-divpad (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_15, LEVEL_21: 772/804 linked bytes, 170 differing words,
 * first differing word +0x14.
 *
 * Retry: Recover the reservation and basis temporary lifetimes, then compare the two leading
 * rand calls and the final sound argument order.
 */

typedef struct SoundOwner SoundOwner;
typedef struct Voice Voice;

typedef struct {
    float x, y, z;
} Point;

typedef struct {
    char pad00[0x34];
    float angleMin;
    float angleMax;
} Settings;

typedef struct {
    char pad00[0x38];
    Settings *settings;
    char pad3C[8];
    float span;
} Emitter;

typedef struct {
    float right[3];
    float up[3];
    Point direction;
    Point start;
    float age;
    Point end;
    Point reverse;
    unsigned char enabled;
    unsigned char hidden;
    char pad4E[2];
    float cosine;
    float sine;
    const void *type;
    float noise[2];
    void *voice;
} Particle;

typedef struct {
    int count;
    char pad04[0xC];
} Reservation;

typedef struct {
    char pad00[0x30];
    Point listener;
} Listener;

typedef struct {
    char pad00[0x320];
    char owner[0x10];
    float maxDistanceSquared;
} AudioState;

typedef struct {
    char pad00[8];
    float f15;
    float f12;
    float f13;
    char pad14[0x14];
    float f14;
} Preset;

extern Listener D_00177D78;
extern AudioState D_002F2FE0;
extern Preset D_0015D5C8[41];
extern char D_0016F748[];
extern Particle *func_080558(Reservation *result, Emitter *emitter, int count);
extern void func_0EBEC0(float *right, float *up, const Point *direction);
extern Voice *func_12B2C0(int index, SoundOwner *owner, void *point, void **voice,
                          float f12, float f13, float f14, float f15);
extern int rand(void);
extern float cosf(float angle);

void func_0FCAE0(Emitter *emitter, const Point *position, const Point *direction)
{
    Settings *settings = emitter->settings;
    Reservation reservation;
    Particle *p = func_080558(&reservation, emitter, 1);

    if (reservation.count != 0) {
        float span = emitter->span;
        Point start;
        int sign;
        float minimum, range, angle, c, s;
        float dx, dy, dz;
        unsigned int i;

        start.x = position->x + direction->x * -span;
        start.y = position->y + direction->y * -span;
        start.z = position->z + direction->z * -span;
        p->age = 1.0f;
        func_0EBEC0(p->right, p->up, direction);
        p->direction = *direction;
        p->start = start;
        p->hidden = 0;
        p->enabled = 1;
        p->type = D_0016F748;

        sign = 1 - ((rand() >> 14) & 2);
        minimum = settings->angleMin;
        range = settings->angleMax - minimum;
        angle = (minimum + range * ((float)rand() * 4.6566129e-10f)) * (float)sign;
        c = cosf(angle);
        s = __builtin_sqrtf(1.0f - c * c);
        if (angle < 0.0f)
            s = -s;
        p->cosine = c;
        p->sine = s;

        p->end.x = p->start.x + p->direction.x * span;
        p->end.y = p->start.y + p->direction.y * span;
        p->end.z = p->start.z + p->direction.z * span;
        p->reverse.x = -p->direction.x;
        p->reverse.y = -p->direction.y;
        p->reverse.z = -p->direction.z;
        for (i = 0; i < 2; ++i)
            p->noise[i] = (float)rand() * 4.6566123e-10f;
        p->voice = 0;

        dx = D_00177D78.listener.x - p->start.x;
        dy = D_00177D78.listener.y - p->start.y;
        dz = D_00177D78.listener.z - p->start.z;
        if (!(D_002F2FE0.maxDistanceSquared < dx * dx + dy * dy + dz * dz)) {
            const Preset *preset = &D_0015D5C8[0x28];
            func_12B2C0(0x28, (SoundOwner *)D_002F2FE0.owner, &p->start, &p->voice,
                        preset->f12, preset->f13, preset->f14, preset->f15);
        }
    }
}
