typedef struct Object Object;
typedef struct State State;
typedef struct Spawn Spawn;
typedef struct RenderSlot RenderSlot;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 axes[3];
    Vec4 translation;
} Matrix4;

typedef struct {
    char pad_00[0x0C];
    void *shape_0C;
    void *shape_10;
    void *shape_14;
    char pad_18[0x1C];
} ShapeEntry;

typedef struct {
    char pad_00[4];
    const ShapeEntry *entries;
    char pad_08[0x37];
    unsigned char mode;
} ShapeConfig;

typedef struct {
    char fields[0x68];
} ProxyBank;

struct State {
    State *prev;
    char pad_04[8];
    unsigned short flags;
    char pad_0E;
    unsigned char bank;
    Object *owner;
    State *next;
    char pad_18[0x40];
    Matrix4 basis;
    const Matrix4 *target_matrix;
    char pad_9C[8];
    float vertical_velocity;
    unsigned char target_index;
    char pad_A9[3];
    float opacity;
    unsigned char dim;
};

struct Object {
    Matrix4 matrix;
    const ShapeConfig *config;
    unsigned char shape_index;
    unsigned char mode;
    unsigned char triggered;
    char pad_47[0x11];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    unsigned int color;
};

extern const float D_001D61E8[];
extern ProxyBank D_001DE578[];

extern Spawn *func_13B410(int, int, int, int);
extern void func_15BAB0(Object *, Spawn *);
extern int func_01D418(Vec4 *, Vec4 *, Vec4 *, int, int, float);
extern void func_06F9A8(Object *);
extern void func_15B170(char *, int, int);
extern int func_0749E8(void *, void *, void *);
extern void func_086608(ProxyBank *, State *, Vec4 *, Vec4 *, unsigned int);
extern char *func_15D140(int, int);
extern void func_104488(Matrix4 *, const Matrix4 *, const Matrix4 *);
extern unsigned int func_197EE0(float);
extern void func_15BCA8(RenderSlot *, Object *);
extern void func_08A508(int, int, int, int);

static inline unsigned int proxy_flags(const Object *object)
{
    const ShapeConfig *config = object->config;
    const ShapeEntry *entry = &config->entries[object->shape_index];
    unsigned int flags = (object->flags & 0x1420) | 1;

    if (entry->shape_0C) {
        flags |= 0x80;
    }
    if (entry->shape_10) {
        flags |= 0x100;
    }
    if (entry->shape_14) {
        flags |= 0x200;
    }
    if (config->mode == 1) {
        flags |= 0x800;
    }
    if (object->flags & 8) {
        flags |= 0x400;
    }
    return flags;
}

static inline void detach_proxy(State *state)
{
    if (state->next) {
        state->next->prev = state->prev;
        if (state->prev) {
            state->prev->next = state->next;
        }
        state->next = 0;
    }
}

static inline void update_proxy(State *state, Vec4 *min, Vec4 *max, unsigned int flags)
{
    if (func_0749E8(min, max, state->owner)) {
        int bank = max->xyz.x - min->xyz.x > 8.0f
                || max->xyz.z - min->xyz.z > 8.0f;
        detach_proxy(state);
        state->bank = bank;
        func_086608(&D_001DE578[bank], state, min, max, flags);
    } else {
        detach_proxy(state);
    }
}

void func_15B540(Object *object, float delta)
{
    State *state = object->state;
    Vec4 origin, first, second, min, max;
    unsigned int view;

    switch (object->mode) {
    case 2:
        if (!object->triggered
            && func_13B410((int)object, 0, (int)func_15BAB0, (int)object)) {
            object->triggered = 1;
        }
        break;
    case 5: {
        float height = D_001D61E8[0];

        state->vertical_velocity += D_001D61E8[4];
        object->matrix.translation.xyz.y += state->vertical_velocity;
        state->flags |= 8;
        origin.xyz = object->matrix.translation.xyz;
        origin.xyz.y += height;
        if (func_01D418(&first, &second, &origin, 0x28, 0, D_001D61E8[1])) {
            first.xyz.y -= height;
            object->matrix.translation.xyz = first.xyz;
            func_15B170((char *)object, 3, 0);
        } else if (object->matrix.translation.xyz.y < -5.0f) {
            func_06F9A8(object);
            return;
        }
        state->flags &= ~8u;
        update_proxy(state, &min, &max, proxy_flags(object));
        break;
    }
    case 6:
        if (state->target_matrix) {
            Vec3 *position = &state->basis.translation.xyz;
            const Vec3 *target = (const Vec3 *)func_15D140((int)state->target_matrix,
                                                          state->target_index);
            Vec3 difference;

            difference.x = target->x - position->x;
            difference.y = target->y - position->y;
            difference.z = target->z - position->z;
            position->x += difference.x * 0.1f;
            position->y += difference.y * 0.1f;
            position->z += difference.z * 0.1f;
            func_104488(&object->matrix, &state->basis, state->target_matrix);
            update_proxy(state, &first, &second, proxy_flags(object));
        }
        break;
    }

    if (object->flags & 0x20) {
        return;
    }
    if (state->dim) {
        state->opacity -= delta + delta;
        if (state->opacity < 0.25f) {
            state->opacity = 0.25f;
        }
    } else {
        state->opacity += delta + delta;
        if (state->opacity > 1.0f) {
            state->opacity = 1.0f;
        }
    }
    if (state->opacity >= 1.0f) {
        object->flags &= ~0x40u;
    } else {
        object->flags |= 0x40;
        object->color = (func_197EE0(state->opacity * 255.0f) << 24) | 0xFFFFFF;
    }
    for (view = 0; view < 2; view++) {
        func_08A508((int)func_15BCA8, (int)object, 0, view);
    }
}

/* USA LEVEL_19 links 1400 of 1392 bytes with pinned.
   265 differing words, first at +0x0.
   Recover the 0x80-byte original frame and confirm the render queue callback
   layout. Sharing query slots reduced the frame from 0xB0 to 0x90 with the
   same linked size and word count. */
