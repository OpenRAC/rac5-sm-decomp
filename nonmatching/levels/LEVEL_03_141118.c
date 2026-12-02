/*
 * USA LEVEL_03.REL 141118 with GCC -O2 -G0. The isolated representative link
 * is 792/804 bytes with 166 word differences, first at +0x28. Recover the
 * phase 3/4 branch layout and delay-slot scheduling from the first branch,
 * then review shared local bindings at both placements.
 */

typedef struct {
    void *region;
    void *path;
} Parameters;

typedef struct {
    int priority;
    float radius;
    int chapter;
    int phase;
    unsigned char prompt;
    unsigned char running;
    unsigned char pad12[2];
    unsigned char completed;
    unsigned char needs_setup;
} State;

typedef struct {
    unsigned char pad00[0x45];
    unsigned char mode;
    unsigned char pad46[0x0E];
    Parameters *parameters;
    State *state;
} Object;

extern int D_002336F0;

extern int func_141638(Object *object, void *path);
extern char *func_01A0E0(void);
extern int func_084588(void *region, void *position);
extern unsigned int func_027408(int index, unsigned int bit);
extern void func_027428(int index, unsigned short value, unsigned char bit);
extern int func_024D98(int category, int selector);
extern void func_026530(void);
extern void func_026688(int phase, int mode, int callback, int argument, int object,
                       int selector, int flags);
extern void func_026750(int chapter, int phase, int mode, int callback, int argument,
                       int object, int selector, int flags);
extern void func_1415D0(Object *object);
extern int func_141550(Object *object, unsigned char prompt, int priority, float radius);
extern int func_087DE0(int controller);
extern void func_141010(Object *object, unsigned char old_mode, unsigned char new_mode);

void func_141118(Object *object)
{
    Parameters *parameters = object->parameters;
    State *state = object->state;
    int started;
    int confirmed;
    int chapter;

    if (parameters == 0 || state == 0)
        return;

    if (state->needs_setup) {
        if (!func_141638(object, parameters->path))
            return;
        state->needs_setup = 0;
    }
    if (!func_084588(parameters->region, func_01A0E0()))
        return;

    confirmed = 0;
    started = 0;
    if (D_002336F0 == 3) {
        if (!func_027408(8, 3) && !state->running) {
            state->chapter = 3;
            state->completed = 0;
            started = 1;
            state->phase = 3;
            state->running = 1;
            func_026688(3, 1, (int)func_1415D0, 0, (int)object, -1, 1);
        }
        chapter = D_002336F0;
        if (chapter == 0x16)
            chapter = 3;
        else if (chapter == 0x17)
            chapter = 6;
        if (!func_027408(chapter * 2 + 2, 4) && func_024D98(0x14, -1) &&
            !state->running) {
            state->chapter = D_002336F0;
            state->completed = 0;
            started = 1;
            state->running = 1;
            state->phase = 4;
            func_026688(4, 1, (int)func_1415D0, 0, (int)object, -1, 1);
        }
        if (state->running) {
            if (!state->completed)
                started = 1;
            else
                state->running = 0;
        }
    } else if (D_002336F0 == 0x17) {
        if (!func_027408(0xE, 3) && !state->running) {
            state->completed = 0;
            state->running = 1;
            started = 1;
            func_026530();
            state->phase = 3;
            state->chapter = 6;
            func_026750(6, 3, 1, (int)func_1415D0, 0, (int)object, -1, 1);
        }
        if (!func_027408(0xE, 4) && func_024D98(0x12, -1) && !state->running) {
            state->phase = 4;
            state->completed = 0;
            state->running = 1;
            state->chapter = 6;
            func_026750(6, 4, 0, (int)func_1415D0, 0, (int)object, -1, 1);
            started = 1;
            func_027428(0xE, 1, 4);
            func_027428(0xAC, 1, 4);
        }
        if (state->running) {
            if (state->completed)
                state->running = 0;
            started = 1;
        }
    }

    if (!started) {
        func_141550(object, 1, 2, 2.0f);
        confirmed = (func_087DE0(2) & 0x1000) != 0;
    }
    if (confirmed)
        func_141010(object, object->mode, 2);
}
