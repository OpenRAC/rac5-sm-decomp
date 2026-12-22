/* RAC5 role
 * Symbol: func_15B148
 * Name: UpdateTimedHitState
 * Kind: inferred
 * Subsystem: Object states / Attack
 * Confidence: medium
 * Behavior: Counts the frames of an object state. From the 27th frame on it
 *   probes for a hit at the object's scale and, when there is one, forwards
 *   the object's position and a value from the level tuning table to the
 *   global manager. When the animation has ended it chooses the next state and
 *   changes to it, using state 14 in place of 13.
 * Evidence: func_014358 searches around a point in front of the object,
 *   func_01A4B0 passes the position, raised by 0.5, to a manager's method,
 *   func_07CAB8 tests the end of the animation and func_15C960 returns the
 *   next state. The tuning value is column 0 of the row given by func_028290.
 *   The kind of object is not identified.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15B148; one complete USA placement
 */

/* LEVEL_01.REL:0x15B148 */
typedef struct {
    char pad_00[0x44];
    float scale;
} Properties;

typedef struct {
    char pad_00[0x60];
    int frames;
} Data;

typedef struct {
    char pad_00[0x30];
    float position[4];
    char pad_40[5];
    unsigned char state;
    char pad_46[0xE];
    Properties *properties;
    Data *data;
} Object;

typedef struct {
    char pad_00[0x20];
    float values[4][4][4];
} Tuning;

extern Tuning D_00219E00;
extern int D_0021A7F0;

extern int func_014358(Object *o, float height, float range, float threshold);
extern int func_01A4B0(float amount, float lift, int a, int b, float *position, int c, Object *source);
extern int func_07CAB8(Object *o, int mode);
extern int func_15C960(Object *o);
extern void func_15C260(Object *o, unsigned char old_state, unsigned char new_state);
extern int func_028290(void);

static __inline__ float GetTuning(int column)
{
    return D_00219E00.values[D_0021A7F0 - 1][func_028290()][column];
}

void func_15B148(Object *o)
{
    Data *data = o->data;
    Properties *properties = o->properties;
    int state;

    data->frames++;
    if (data->frames >= 27.0f
        && func_014358(o, properties->scale * 1.2f, properties->scale * 2.0f, 0.8660254f))
        func_01A4B0(GetTuning(0), 0.5f, 2, 1, o->position, 0, o);
    if (func_07CAB8(o, 0)) {
        state = func_15C960(o);
        if (state == 13)
            func_15C260(o, o->state, 14);
        else
            func_15C260(o, o->state, state);
    }
}
