/* USA LEVEL_08.REL 0x1B1B18, 380-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 396 bytes with
 * 88 differing words, first at +0x24.
 * Recover the initial two constant-call setup and the short-field counter branch layout.
 */
typedef struct {
    float v[3];
} Vec3;

typedef struct {
    float x, z;
} Point2;

typedef struct {
    char pad00[0xE4];
    Vec3 current;
    char padF0[0xC];
    unsigned short remaining, ticks, interval;
    char pad102[0x2C2];
    float intensity;
    unsigned char phase;
} State;

typedef struct {
    char pad00[0x30];
    char record[0x15];
    unsigned char mode;
    char pad46[0x12];
    State *state;
} Entity;

extern float D_0026F55C;
extern void func_003718(int first, int second, float x, float y);
extern float func_0013D8(void);
extern void func_003A58(void *record, int flag, float a, float b);
extern void func_003400(float a, float b);
extern void func_003C58(void);
extern void func_003C08(int value);
extern void func_1B38D0(Entity *entity);
extern void func_0BCE20(int owner, unsigned char flag, float value, float amount);
extern int func_084A40(char *entity, int mode);
extern void func_084C98(Entity *entity, unsigned int idx, float x, int a, int b, float y);
extern int func_1B00D8(Entity *entity);
extern void func_1B22A0(Entity *entity, int mode, int next);
extern void func_1B3F30(Point2 *point);
extern void func_1B48D8(Vec3 *out, Vec3 *sample);

void func_1B1B18(Entity *entity)
{
    State *state;

    func_003718(100, 0, 8.0f, 1.0f);
    func_003A58(entity->record, 0, 1.0f, -func_0013D8());
    func_003400(0.0f, 0.0f);
    func_003C58();
    func_003C08(0);
    func_1B38D0(entity);
    state = entity->state;
    func_0BCE20(0x662, 0x5A, 1.0f, state->intensity);

    if (state->phase == 5) {
        if (func_084A40((char *)entity, 0) == 0)
            return;
        state->phase = 4;
        func_084C98(entity, 4, 0.15f, 0, 1, 0.0f);
    }

    if (state->ticks == 0) {
        Point2 point;
        Vec3 sample;

        if (state->remaining == 0) {
            int next = func_1B00D8(entity);
            func_1B22A0(entity, entity->mode, next);
            return;
        }
        func_1B3F30(&point);
        sample.v[0] = point.x;
        sample.v[2] = point.z;
        sample.v[1] = D_0026F55C;
        func_1B48D8(&state->current, &sample);
        state->ticks = state->interval;
        --state->remaining;
    }
    --state->ticks;
}
