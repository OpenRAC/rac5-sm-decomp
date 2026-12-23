/* RAC5 role
 * Symbol: func_1901B8
 * Name: Level10TinyCar_Update
 * Kind: descriptive
 * Subsystem: Moby classes / Level10TinyCar
 * Confidence: high
 * Behavior: Update of the tiny car. In state 0 it shows a prompt while the
 *   hero stands in the trigger volume and calls the movie function with number
 *   7 when one button of the pad is pressed; the completion callback puts the
 *   car in state 1, which goes on to state 2. State 2 calls the movie function
 *   with number 1 unless the current mode record already holds 7, and returns
 *   to state 0.
 * Evidence: The class callback table names the address
 *   Level10TinyCar::update. func_084D08 tests a point against a volume,
 *   func_130310 looks up a text, func_0882F0 returns the pad buttons and
 *   func_026088 starts a movie with a completion callback, here func_1902D8.
 *   The meaning of the numbers 7 and 1 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1901B8; one complete USA placement
 */

/* LEVEL_10.REL:0x1901B8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Hero;

typedef struct {
    int id;
    int first;
    int second;
} GameMode;

typedef struct {
    void *volume;
} Settings;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x54 - 0x46];
    Settings *settings;
} TinyCar;

typedef void (*MovieCompletion)(void *context);

extern Hero D_0023E540;

extern GameMode *func_019E80(GameMode *mode);
extern void func_026088(int movie, int fade, MovieCompletion completion, MovieCompletion secondary, void *context, int a5,
                        int a6);
extern int func_084D08(const void *volume, const Vec3 *point);
extern int func_0882F0(int pad);
extern int func_0A19F0(int value);
extern void func_0B6680(void *title, char *text, void *a2, void *a3);
extern char *func_130310(int key);
extern void func_1902D8(void *context);

static inline Hero *GetHero(void)
{
    return &D_0023E540;
}

void func_1901B8(TinyCar *car)
{
    Settings *settings = car->settings;
    GameMode mode;

    switch (car->state) {
    case 0:
        if (func_084D08(settings->volume, &GetHero()->position)) {
            func_0B6680(0, func_130310(0x26C), 0, 0);
            if (func_0882F0(1) & 0x1000)
                func_026088(7, 1, func_1902D8, 0, car, -1, 1);
        }
        break;
    case 1:
        car->state = 2;
        break;
    case 2:
        func_019E80(&mode);
        if (mode.id != 7) {
            func_0A19F0(0);
            func_026088(1, 0, 0, 0, 0, -1, 1);
        }
        car->state = 0;
        break;
    }
}
