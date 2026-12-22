/* RAC5 role
 * Symbol: func_10A5E8
 * Name: UpdateEmitterGroups
 * Kind: inferred
 * Subsystem: Giant Clank / Emitters
 * Confidence: medium
 * Behavior: Updates every emitter of each group: places it in front of its
 *   owner and blends its size and opacity by the current phase.
 * Evidence: Its case table has 5 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10A5E8, LEVEL_21.REL + 0x10A5E8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10A5E8 */
struct Vec {
    float x;
    float y;
    float z;
    float w;
};

struct Settings {
    char pad00[0x20];
    float width;
    float opacity;
};

struct Phase {
    char pad00[0xA0];
    int state;
    float progress;
};

struct Look {
    char pad00[0x14];
    struct Settings *settings;
    char pad18[0xC];
    float width;
    float opacity;
};

struct Emitter {
    struct Emitter *next;
    char pad004[0x80];
    char rotation[0x18];
    struct Vec direction;
};

struct Node {
    struct Node *next;
    char pad04[8];
    char **items;
};

struct World {
    char pad00[8];
    struct Node *nodes;
};

extern char D_002EFA20[];
extern void func_0ECD00(void *out, void *a, void *rotation, float x, float y, float z);
extern void func_11EBC8(void *phase, void *context, struct Vec *position, void *matrix);

static inline void AddScaled(struct Vec *out, struct Vec *a, struct Vec *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Scale(struct Vec *out, struct Vec *a, float k)
{
    out->x = k * a->x;
    out->y = k * a->y;
    out->z = k * a->z;
}

static inline float Blend(float a, float b, float t)
{
    return (b - a) * t + a;
}

void func_10A5E8(struct World *world)
{
    float matrix[12];
    struct Vec position;
    struct Vec offset;
    struct Node *node;
    char *item;
    struct Phase *phase;
    struct Look *look;
    float scale;
    float amount;

    for (node = world->nodes; node != 0; node = node->next) {
        for (item = *node->items; item != 0; item = *(char **)item) {
            scale = 1.0f / *(float *)(item + 0x218);
            phase = (struct Phase *)(item + 0x338);
            func_0ECD00(matrix, 0, item + 0x84, scale, scale, scale);
            AddScaled(&position, (struct Vec *)(item + 0xA8), (struct Vec *)(item + 0x9C), 3.3f);
            func_11EBC8(phase, D_002EFA20, &position, matrix);
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 10.0f;
            switch (phase->state) {
            case 1:
                amount = phase->progress;
                break;
            case 2:
            case 3:
                amount = 1.0f;
                break;
            case 4:
                amount = 1.0f - phase->progress;
                break;
            case 0:
            default:
                amount = 0.0f;
                break;
            }
            Scale((struct Vec *)(item + 0x2FC), &offset, amount);
            look = (struct Look *)(item + 0x2E4);
            look->width = Blend(look->settings->width, 0.20000003f, amount);
            look->opacity = Blend(look->settings->opacity, 0.75f, amount);
        }
    }
}
