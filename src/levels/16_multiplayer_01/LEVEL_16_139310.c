/* USA LEVEL_16.REL:0x139310, 448-byte body.
 * Measured with gnu-ee-trial / gnu-ee-trial -quiet -O2 -G0.
 * Linked 448/448 bytes, 0 differing words.
 */
typedef struct Obj Obj;

typedef struct {
    char pad0[0x30];
    float f_30;
    float f_34;
    float f_38;
    char pad1[0x58 - 0x3C];
    char *f_58;
} Marker;

typedef struct {
    float f_00;
    float f_04;
    float f_08;
} MarkerPoint;

typedef struct {
    char pad00[0x2C];
    void *include;
    char *context;
    void *exclude;
} Filter;

typedef struct {
    char pad00[0x50];
    int remaining;
    char pad54[8];
    Marker *tracked;
    char pad60[0x10];
    unsigned char index;
} State;

struct Obj {
    char pad00[0x30];
    float position[3];
    char pad3C[9];
    unsigned char mode;
    char pad46[0xE];
    Filter *filter;
    State *state;
};

typedef struct {
    char pad00[0x59C];
    Marker *marker;
} Player;

extern char D_001D2078[];
extern Player *func_112CE8(unsigned int index);
extern void func_13A010(Marker *marker, MarkerPoint *point);
struct TriggerVolume;
extern int func_0763F8(const struct TriggerVolume *volume, const float *point);
extern void func_1394D0(Obj *obj, unsigned char mode, unsigned char next);
extern int func_14AC80(char *context, unsigned int index, char *transform);

static __inline__ void subtract(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ unsigned char track_player(Obj *obj)
{
    Filter *filter = obj->filter;
    State *state = obj->state;
    unsigned int i;
    union {
        float values[4];
        MarkerPoint marker;
    } point;
    float delta[3];

    if (filter->include != 0) {
        for (i = 0; i < 2; i++) {
            Player *player = func_112CE8(i);
            if (player == 0 || player->marker == 0) {
                continue;
            }
            func_13A010(player->marker, &point.marker);
            if (func_0763F8((const struct TriggerVolume *)filter->include, point.values) == 0) {
                continue;
            }
            if (filter->exclude == 0 || func_0763F8((const struct TriggerVolume *)filter->exclude, point.values) == 0) {
                subtract(delta, point.values, obj->position);
                if (delta[0]*delta[0] + delta[1]*delta[1] + delta[2]*delta[2] <= 625.0f) {
                    state->tracked = player->marker;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void func_139310(Obj *obj)
{
    State *state = obj->state;
    Filter *filter = obj->filter;

    state->remaining--;
    if (track_player(obj)) {
        func_1394D0(obj, obj->mode, 5);
    } else if (state->remaining <= 0) {
        func_1394D0(obj, obj->mode, 4);
    } else if (func_14AC80(filter->context, state->index, D_001D2078) != 0) {
        func_1394D0(obj, obj->mode, 4);
    }
}
