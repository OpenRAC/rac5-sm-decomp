/* USA LEVEL_22.REL, 0x12F910. RaceController initialization.
 * Pinned GNU EE and SN link.
 * Both placements link 708/704 bytes.
 * Level 22 differs by 23 words from +0x44.
 * Level 23 differs by 49 words from +0x30 with literal bindings.
 * Reconcile the score-byte accessor contract and the per-placement bindings.
 */

typedef struct {
    char pad00[8];
    float *lengths;
    char pad0C[8];
    unsigned short count;
} Course;

typedef struct {
    unsigned int course;
    unsigned int required04;
    unsigned int required08;
    char pad0C[4];
    unsigned int optional[32];
} RaceConfig;

typedef struct {
    char pad00[0x40];
    void *racers[4];
    char pad50[0x50];
    float course_length;
    float fA4;
    int wA8;
    char padAC;
    unsigned char selected_racer;
    char padAE[3];
    unsigned char race_kind;
    unsigned char bB2;
    char padB3;
    signed char bB4;
    unsigned char bB5;
    unsigned char bB6;
    unsigned char bB7;
    unsigned char bB8;
    unsigned char bB9;
    unsigned char bBA;
} RaceState;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    RaceConfig *config;
    RaceState *state;
} RaceController;

extern int D_00165D74;
extern unsigned char D_001554EC;
extern int D_00177C70;
extern RaceController *D_001668A4;
extern int D_001668B0;

extern void func_130BB0(RaceController *controller);
extern void func_105910(int value);
extern unsigned int func_105888(void);
extern void func_12FE00(RaceController *controller, unsigned char mode, int next);
extern int func_0AA7E0(int value);
extern unsigned int func_021D98(unsigned int index, unsigned int mask);
extern void func_021E10(int index, unsigned char set, unsigned char clear);

static __inline__ int relocate(unsigned int *field)
{
    unsigned int offset = *field;

    if (offset == 0)
        return 0;
    *field = D_00165D74 + offset;
    return 1;
}

int func_12F910(RaceController *controller)
{
    RaceConfig *config = controller->config;
    RaceState *state = controller->state;
    Course *course;
    unsigned char i;
    unsigned int segment;
    unsigned int previous;
    unsigned int current;

    if (!relocate(&config->required08) || !relocate(&config->required04) ||
        !relocate(&config->course))
        return 0;

    state->selected_racer = 0xFF;
    for (i = 0; i < 4; ++i)
        state->racers[i] = 0;
    for (i = 0; i < 32; ++i)
        relocate(&config->optional[i]);

    func_130BB0(controller);
    if (D_001554EC && D_00177C70 == 0x17)
        func_105910(5);

    state->race_kind = func_105888();
    state->course_length = 0.0f;
    course = (Course *)config->course;
    if (course->lengths != 0) {
        for (segment = 0; segment < course->count; ++segment) {
            state->course_length += course->lengths[segment];
            course = (Course *)config->course;
        }
    } else {
        state->course_length = 10000.0f;
    }
    D_001668A4 = controller;
    state->bB4 = -1;
    state->bB2 = 0;
    state->fA4 = 0.0f;
    state->bB5 = 0;
    if (state->race_kind == 5) {
        if (D_00177C70 == 0x16) {
            func_12FE00(controller, controller->mode, 5);
            func_0AA7E0(0x16);
        } else {
            func_12FE00(controller, controller->mode, 1);
        }
    } else {
        func_12FE00(controller, controller->mode, 2);
    }
    state->bB6 = 0;
    state->bB7 = 0;
    state->bB8 = 0;
    state->bB9 = 0;
    state->bBA = 0;

    previous = func_021D98(0x8F, 0xFF);
    current = func_021D98(0x8C, 0xFF);
    if (previous < current && previous < 2)
        func_021E10(0x8F, current, 0xFF);

    if (D_001668B0 >= 0)
        func_105910(D_001668B0);
    state->wA8 = 0;
    return 1;
}
