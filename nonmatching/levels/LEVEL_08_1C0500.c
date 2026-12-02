/* USA LEVEL_08.REL 0x1C0500.
 * Profile gnu-ee-trial linked 716/704 bytes.
 * 138 differing words, starting at +0x8.
 * Next trial. Compare mode 10 and mode 11 reward and removal paths, and recover
 * the float save lifetimes around the hit/death state transitions.
 */

typedef struct {
    char pad0[0x24];
    unsigned int type;
} Class;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct Registration Registration;
typedef struct O07C670 O07C670;

typedef struct {
    char pad0[0x30];
    Registration *registration;
    int immune;
    char pad38[6];
    unsigned char flinch_enabled;
} RamSettings;

typedef struct {
    char pad0[0x24];
    Vec4 knockback;
    char pad34[0x0C];
    float health;
    char pad44[4];
    int flinch_timer;
    unsigned char registration_index;
} RamState;

typedef struct Ram {
    char pad0[0x40];
    Class *class;
    char pad44;
    unsigned char mode;
    char pad46[0x0E];
    RamSettings *settings;
    RamState *state;
    char pad5C[8];
    unsigned int flags;
} Ram;

extern int D_00264470;
extern unsigned char D_002801B0[];
extern void func_017980(Ram *, int, Registration *, unsigned char);
extern void func_0845F8(O07C670 *, int);
extern void func_21D820(int, float);
extern void func_21D890(float);
extern void func_20A188(Vec4 *, Ram *, Vec3 *, Vec4 *, Ram *, float, float);
extern void func_014EB8(Vec3 *, Ram *, Vec3 *, Vec4 *, Ram *);
extern void func_1C1258(Ram *, int, int);

static inline void release_ram(Ram *ram)
{
    func_21D820((int)ram, 0.6f);
    func_21D890(0.6f);
    func_0845F8((O07C670 *)ram, 1);
}

int func_1C0500(Ram *ram, int code, int flinch, Vec3 *position,
                Vec4 *direction, Ram *source, float damage)
{
    RamSettings *settings = ram->settings;
    RamState *state = ram->state;
    float health;

    if (code != 7 && (settings->immune || (ram->flags & 8) || ram->mode == 0x10)) {
        return 1;
    }
    if (code == 6 && 0.0f < state->health) {
        func_017980(ram, 1, settings->registration, state->registration_index);
    } else if (code == 7) {
        func_017980(ram, 0, settings->registration, state->registration_index);
    } else if (code == 10) {
        release_ram(ram);
        return 3;
    }

    health = state->health - damage;
    state->health = health;
    if (health <= 0.0f) {
        func_017980(ram, 0, settings->registration, state->registration_index);
        if (code == 11) {
            release_ram(ram);
        } else {
            func_20A188(&state->knockback, ram, position, direction, source,
                        0.2666666805744171f, 0.23333334922790527f);
            func_1C1258(ram, ram->mode, 0x14);
        }
        if (D_00264470 == 8 && (unsigned int)(D_002801B0[0xD] - 1) < 0x3F
            && (source == 0 || source->class->type != 0x131380AC)) {
            ++D_002801B0[9];
        }
        return 3;
    }

    if (state->flinch_timer <= 0 && flinch
        && (ram->mode != 1 || settings->flinch_enabled != 0)) {
        func_014EB8(&state->knockback.v, ram, position, direction, source);
        state->knockback.w = 0.0f;
        func_1C1258(ram, ram->mode, 0x13);
    }
    return 2;
}
