/* RAC5 role
 * Symbol: func_181EA8
 * Name: GiantClankGrowthPad::update
 * Kind: descriptive
 * Subsystem: Moby classes / GiantClankGrowthPad
 * Confidence: high
 * Behavior: Per-frame update of the pad. It waits until the movie bit of the
 *   pad is set, then emits particles while the player is within 40 units. In
 *   state 0 it makes the giant form the controlled object when configured,
 *   moves the player onto the pad, and starts the intro movie. In state 1 it
 *   shows a prompt while the player stands on the pad and starts the growth
 *   movie on the action button.
 * Evidence: The class table names this slot GiantClankGrowthPad::update.
 *   func_027888 tests one bit of a saved word, func_1F8360 emits particles
 *   from the source D_0021BF80, func_06C888 changes the controlled object,
 *   func_026D70 starts a movie with func_182288 as its completion, and
 *   func_0B7508 shows a text. The button is bit 0x1000 of pad value 2.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x181EA8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x181EA8 */
typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Config {
    char pad_00[4];
    int movie;
    int intro_movie;
    unsigned char switch_player;
    unsigned char text;
    short unlock_bit;
} Config;

typedef struct State {
    char pad_00[8];
    float emission;
} State;

struct Object {
    Matrix matrix;
    char pad_40[5];
    unsigned char state;
    unsigned char prompted;
    char pad_47[0xD];
    Config *config;
    State *data;
};

typedef struct Player {
    Matrix matrix;
    char pad_040[0x334 - 0x40];
    Object *pad;
    char pad_338[0x59C - 0x338];
    Object *object;
} Player;

typedef struct Emitter {
    Vec3 position;
    float minimum;
    float maximum;
    float range;
} Emitter;

typedef struct Source {
    void *style;
    Emitter *emitter;
    Vec3 *axis;
} Source;

typedef struct Entry {
    char pad_00[0xC];
    Object *objects;
    char pad_10[0x14];
    unsigned int key;
    char pad_28[0x1C];
} Entry;

typedef struct Registry {
    char pad_00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef void (*MovieCompletion)(void *context);

extern int D_0022F4F0;
extern Player D_0024AA40;
extern struct {
    int value;
} D_0021BF7C;
extern Emitter D_0021BF80;
extern char D_0021BF98[];
extern Vec3 D_0022CB78;
extern Registry *D_0021B090;
extern int D_0021BFD0[];
extern float floorf(float x);
extern unsigned int func_027888(int index, unsigned int bit);
extern void func_1F8360(int pool, void *style, Emitter *emitter, Vec3 *axis, int count, float first, float step);
extern void func_06C888(Object *current, Object *object);
extern void func_04C4D8(Player *player, Matrix *matrix);
extern void func_026D70(int movie, int mode, MovieCompletion completion, MovieCompletion secondary, void *context, int a, int b);
extern void func_0B7460(void *value);
extern char *func_1354B0(int key);
extern void func_0B7508(void *a, void *text, void *c, void *d);
extern int func_08A058(int pad);
extern void func_182288(void *context);

static inline unsigned int IsMovieSeen(int movie)
{
    int level = D_0022F4F0;

    if (level == 0x16)
        level = 3;
    else if (level == 0x17)
        level = 6;
    return func_027888(level * 2 + 2, (unsigned char)movie);
}

static inline float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Emit(int pool, const Source *source, float rate, float *timer)
{
    float step;
    float fraction;
    float total;
    float whole;

    step = rate != 0.0f ? 1.0f / rate : 0.0f;
    fraction = *timer;
    total = fraction + rate;
    whole = floorf(total);
    if (whole > 0.0f) {
        func_1F8360(pool, source->style, source->emitter, source->axis, (int)whole, (1.0f - fraction) * step, step);
        *timer = total - whole;
    } else {
        *timer = total;
    }
}

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0021B090->count; i++) {
        if (D_0021B090->entries[i].key == key)
            return &D_0021B090->entries[i];
    }
    return 0;
}

void func_181EA8(Object *object)
{
    Config *config = object->config;
    State *data = object->data;
    Player *player;

    if (config->unlock_bit != -1) {
        if (!IsMovieSeen(config->unlock_bit))
            return;
        config->unlock_bit = -1;
    }
    player = &D_0024AA40;
    if (DistanceSquared(&object->matrix.position, &player->matrix.position) <= 1600.0f) {
        Source source;

        Copy(&D_0021BF80.position, &object->matrix.position);
        D_0021BF80.position.y += 0.5f;
        source.axis = &D_0022CB78;
        source.emitter = &D_0021BF80;
        source.style = D_0021BF98;
        Emit(D_0021BF7C.value, &source, 100.00001f, &data->emission);
    }
    switch (object->state) {
    case 0: {
        Matrix matrix;

        if (config->switch_player) {
            Object *current = player->object;
            Object *giant = FindEntry(0x9B5CFBD6)->objects;

            if (current != giant)
                func_06C888(current, giant);
        }
        matrix = object->matrix;
        matrix.position.y += 0.46f;
        func_04C4D8(&D_0024AA40, &matrix);
        object->state = 1;
        func_026D70(config->intro_movie, 0, 0, 0, 0, -1, 1);
        break;
    }
    case 1:
        if (player->pad == object) {
            if (object->prompted) {
                func_0B7460(0);
                object->prompted = 0;
            }
            func_0B7508(0, func_1354B0(D_0021BFD0[config->text]), 0, 0);
            if (func_08A058(2) & 0x1000)
                func_026D70(config->movie, 1, func_182288, 0, object, -1, 1);
        } else {
            object->prompted = 1;
        }
        break;
    }
}
