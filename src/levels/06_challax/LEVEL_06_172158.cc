/* RAC5 role
 * Symbol: func_172158
 * Name: UpdateLaserTracerBeam
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: high
 * Behavior: Runs the beam of the laser tracer for one frame. It continues
 *   from the last stored contact, or sweeps the new part of the beam through
 *   the level grid and then through the registered objects near it, and so
 *   finds where the beam ends. It damages the objects that the beam crosses:
 *   all of them with the wide beam, otherwise the nearest one and the next one
 *   behind it as long as each hit destroys its target. Objects near the end
 *   point and along two side beams are damaged once each as well. It leaves
 *   sparks, sounds and a scorch mark at the end point.
 * Evidence: func_10C770 is the accepted ray test against the level grid,
 *   func_10CEA8 and func_01E748 the ones against a mesh and a shape list,
 *   func_01ABE8 collects the objects near a point, and func_022D30 returns the
 *   level of gadget 11, which selects the row of the damage table D_00207BD8.
 *   func_171950, func_171BB8 and func_171CC8 emit the particles and
 *   func_1CD708 the mark. The meaning of the result 3 of the damage callback,
 *   taken as destroyed, follows from the credit call func_0153D0. An unused
 *   local of 16 bytes keeps the frame layout; no instruction touches it.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x172158; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x172158 */
struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
};

struct Basis {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
};

struct Tag {
    unsigned short flags;
    unsigned short material;
};

struct Shapes {
    unsigned char count;
    char pad_01[3];
    void *items;
};

struct Model {
    char pad_00[0xC];
    Shapes *shapes;
    Shapes *hit_shapes;
    int mesh;
    char pad_18[0x10];
    float height;
    char pad_2C[8];
};

struct Definition {
    char pad_00[0x3C];
    unsigned int flags;
};

struct Object;

struct ObjectClass {
    char pad_00[4];
    Model *models;
    int mesh;
    char pad_0C[4];
    Definition *definition;
    char pad_14[0xC];
    int (*hit)(Object *object, int type, int hit_class, Vec4 *position, Vec4 *direction, Object *source, float damage);
};

struct Object {
    Matrix matrix;
    ObjectClass *type;
    unsigned char model;
    char pad_45[0x1F];
    unsigned int flags;
};

struct Node {
    char pad_00[2];
    unsigned char kind;
    char pad_03;
    Object *object;
};

struct Cell {
    char pad_00[0x68];
};

struct DamageInfo {
    int kind;
    float amount;
    int element;
    int hit_class;
};

struct GadgetInfo {
    char pad_00[0x3C];
    int level;
};

struct Player {
    char pad_00[0xF8];
    int team;
    char pad_FC[0x4A0];
    Object *hand;
};

struct State {
    Player *player;
};

struct Gadget {
    Matrix matrix;
    char pad_40[0x18];
    State *state;
};

struct Beam {
    char pad_00[0x68];
    float pulse;
    char pad_6C[8];
    Basis frame;
    Vec3 muzzle;
    float length;
    char pad_A8[0xC];
    unsigned char touching;
    char pad_B5[3];
    float hit_length;
    Vec3 hit_direction;
    Vec3 hit_point;
    Vec3 hit_normal;
    Object *hit_object;
};

struct MarkType {
    char pad_00[0x68];
};

struct BeamSettings {
    char pad_00[0xD0];
    unsigned char sparks;
    char pad_D1[3];
    float spark_size;
    char pad_D8[0x104];
    unsigned char marks;
    char pad_1DD[3];
    MarkType mark;
    float side;
    float radius;
};

struct Disc {
    char pad_00[0x10];
};

struct Placement {
    Vec3 *center;
    Vec3 *right;
    Vec3 *up;
};

struct MarkEmitter {
    MarkType *type;
    Disc *disc;
    Placement place;
    Object *object;
};

extern "C" {
extern int D_001F599C;
extern Disc D_001F7008;
extern DamageInfo D_00207BD8[];
extern const Vec3 D_002107C8;
extern Cell D_0021C478[2];
extern Node **D_0021C548;
extern struct {
    int value;
} D_00383834;

extern float sqrtf(float x);
extern int func_0153D0(Player *player, int weapon, Object *object, int result);
extern int func_01ABE8(Object **result, int capacity, Vec3 *center, int mask, int value, int classes, int detail, float radius);
extern int func_01E748(float *distance, float limit, Vec3 *normal, const Vec3 *from, const Vec3 *direction, void *items, int count, Object *object);
extern GadgetInfo *func_022D30(int weapon, int team);
extern Matrix *func_037B90(void);
extern int func_067940(Player *player);
extern int func_08EAF8(Node **out, Cell *cell, const Vec3 *from, const Vec3 *direction, float length, int mask, int value);
extern void func_0E89F0(int effect, Vec3 *position);
extern int func_10C770(float *distance, Vec3 *normal, Tag *tag, const Vec3 *from, const Vec3 *direction, int mesh, int mask, float limit);
extern int func_10CEA8(float *distance, Vec3 *normal, Tag *tag, const Vec3 *from, const Vec3 *direction, int mesh, Object *object, int mask, float limit);
extern void func_11C1B8(Vec3 *out, Basis *matrix, Vec3 *in, int count);
extern void func_11C388(Vec3 *out, Matrix *matrix, const Vec3 *in);
extern void func_11C4F0(Vec3 *out, Basis *matrix, Vec3 *in);
extern void func_11CE50(Basis *out, Object *object, int unused);
extern void func_11D788(Vec3 *right, Vec3 *up, const Vec3 *forward, const Vec3 *guide);
extern void func_11D9E8(Vec3 *right, Vec3 *up, const Vec3 *forward);
extern void func_170528(int sound, Vec3 *position, float volume);
extern void func_171950(Beam *beam, float size, Vec3 *point, Vec3 *normal, float length);
extern void func_171BB8(Beam *beam, Vec3 *point, int count, float size, float length);
extern void func_171CC8(Beam *beam, float length, Vec3 *point, Vec3 *direction, BeamSettings *settings, int split);
extern void func_171FA0(Beam *beam, Vec3 *point);
extern void func_1CD708(int system, MarkEmitter *emitter, int count, float time, float step);
void func_172158(Gadget *gadget, Beam *beam, BeamSettings *settings, int wide, int split);
}

inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

inline void SetPoint(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

inline void SetDirection(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0.0f;
}

inline void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Scale(Vec3 *out, float k, const Vec3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

inline ObjectClass *GetClass(const Object *object)
{
    return object->type;
}

inline unsigned int GetFlags(const Object *object)
{
    return object->flags;
}

inline Shapes *GetHitShapes(const Model *model)
{
    return model->hit_shapes;
}

inline int GetMesh(const Model *model)
{
    return model->mesh;
}

inline Object *GetObject(const Node *node)
{
    return node->object;
}

inline Definition *GetDefinition(const Object *object)
{
    return object->type->definition;
}

inline bool IsGone(const Object *object)
{
    unsigned int flags = GetFlags(object);

    return (flags & 0x2E) || !(flags & 1);
}

inline bool IsStatic(const Object *object)
{
    unsigned int flags = GetDefinition(object)->flags;

    return !IsGone(object) && !(flags & 0x22);
}

inline Model *GetModel(const Object *object)
{
    return &GetClass(object)->models[object->model];
}

inline int Gather(const Vec3 *from, const Vec3 *direction, int mask, int value, float length)
{
    Node **out = D_0021C548;

    for (unsigned int i = 0; i < 2; i++)
        out += func_08EAF8(out, &D_0021C478[i], from, direction, length, mask, value);
    return out - D_0021C548;
}

inline Object *GetShapes(Node *node, int *mesh, Shapes **shapes)
{
    Object *object;

    switch (node->kind) {
    case 2: {
        Object *o = GetObject(node);
        Model *model = &GetClass(o)->models[o->model];

        object = o;
        *mesh = model->mesh;
        *shapes = model->shapes;
        break;
    }
    case 3: {
        Object *o = GetObject(node);

        object = o;
        *mesh = o->type->mesh;
        *shapes = 0;
        break;
    }
    case 4: {
        Object *o = GetObject(node);

        object = o;
        *mesh = o->type->mesh;
        *shapes = 0;
        break;
    }
    default:
        *mesh = 0;
        *shapes = 0;
        break;
    }
    return object;
}

inline unsigned char Cast(const Model *model, Object *object, float *distance, Vec3 *normal, const Vec3 *from, const Vec3 *direction, float limit)
{
    const Shapes *shapes = GetHitShapes(model);

    if (shapes)
        return func_01E748(distance, limit, normal, from, direction, shapes->items, shapes->count, object);
    Tag tag;
    return func_10CEA8(distance, normal, &tag, from, direction, GetMesh(model), object, 0, limit);
}

inline float GetDamage(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->amount;
    case 2:
        return info->amount * 0.5f;
    default:
        return info->amount;
    }
}

inline DamageInfo *GetDamageInfo(int index)
{
    return &D_00207BD8[index];
}

inline int Damage(Object *target, int type, int index, Vec4 *position, Vec4 *direction, Object *source)
{
    if (GetClass(target)->hit == 0)
        return -1;
    DamageInfo *info = GetDamageInfo(index);
    ObjectClass *type_of = GetClass(target);
    return type_of->hit(target, type, info->hit_class, position, direction, source, GetDamage(info));
}

inline int GetLevel(const Player *player)
{
    return func_022D30(11, player->team)->level;
}

inline Object *GetHand(const Player *player)
{
    return player->hand;
}

inline int Credit(Player *player, Object *target, int result)
{
    if (result == 3)
        func_0153D0(player, 11, target, 3);
    return result;
}

inline int Attack(Player *player, Object *target, int type, int index, const Vec3 *point, const Vec3 *direction)
{
    Object *hand = GetHand(player);
    int entry = GetLevel(player) + index;
    Vec4 position;
    Vec4 heading;

    SetPoint(&position, point);
    SetDirection(&heading, direction);
    int result = Damage(target, type, entry, &position, &heading, hand);
    return Credit(player, target, result);
}

inline float GetHeight(const Object *object)
{
    return GetModel(object)->height;
}

inline void GetTop(Vec3 *out, const Object *object, float height)
{
    AddScaled(out, (Vec3 *)&object->matrix.position, (Vec3 *)&object->matrix.up, height);
}

inline void Finish(Object *object)
{
    Vec3 position;

    GetTop(&position, object, GetHeight(object));
    func_0E89F0(0x13, &position);
    func_170528(5, &position, 1.0f);
}

inline void LookAlong(Basis *out, const Vec3 *forward)
{
    func_11D9E8(&out->right, &out->up, forward);
    Copy(&out->forward, forward);
}

inline void LookAlong(Basis *out, const Vec3 *forward, const Vec3 *from, const Vec3 *to)
{
    for (;;) {
        if (from) {
            Vec3 step;

            Subtract(&step, to, from);
            float square = Dot(&step, &step);
            if (square > 2.3841858e-07f && square < 9.0f) {
                float along = Dot(&step, forward);

                if (along * along < square * 0.040000003f) {
                    float length = sqrtf(square);
                    Vec3 guide;

                    Scale(&guide, 1.0f / length, &step);
                    func_11D788(&out->right, &out->up, forward, &guide);
                    float stretch = length * 3.0f + 1.0f;
                    Copy(&out->forward, forward);
                    out->up.x *= stretch;
                    out->up.y *= stretch;
                    out->up.z *= stretch;
                    break;
                }
            }
        }
        LookAlong(out, forward);
        break;
    }
}

inline void Rotate(Vec3 *vectors, Basis *matrix, int count)
{
    func_11C1B8(vectors, matrix, vectors, count);
}

inline void Transform(Vec3 *point, Basis *matrix)
{
    func_11C4F0(point, matrix, point);
}

inline void LeaveMark(BeamSettings *settings, const Vec3 *end, const Vec3 *normal, const Vec3 *previous, Object *object)
{
    if (settings->marks) {
        Vec3 point;
        Basis basis;

        AddScaled(&point, end, normal, 0.1f);
        LookAlong(&basis, normal, previous, end);
        if (object) {
            Basis inverse;
            Vec3 *axes = &basis.right;

            func_11CE50(&inverse, object, 0);
            Transform(&point, &inverse);
            Rotate(axes, &inverse, 2);
        }
        MarkEmitter emitter;

        emitter.type = &settings->mark;
        emitter.disc = &D_001F7008;
        emitter.place.center = &point;
        emitter.place.right = &basis.right;
        emitter.place.up = &basis.up;
        emitter.object = object;
        func_1CD708(D_00383834.value, &emitter, 1, 0.0f, 0.0f);
    }
}

inline int GetHitType(int wide)
{
    return wide ? 11 : 1;
}

void func_172158(Gadget *gadget, Beam *beam, BeamSettings *settings, int wide, int split)
{
    int touching = 0;
    int solid = 0;
    Object *hit_object = 0;
    Vec3 normal;
    Vec3 previous_point;
    Vec3 *previous;

    if (beam->touching) {
        previous_point = beam->hit_point;
        previous = &previous_point;
    } else {
        previous = 0;
    }
    if (Dot(&beam->frame.forward, &beam->hit_direction) < 0.99998474f) {
        beam->hit_length = 0.0f;
        beam->touching = 0;
    }
    if (beam->touching && beam->hit_object && IsGone(beam->hit_object)) {
        beam->hit_object = 0;
        beam->touching = 0;
    }
    int searched = 0;
    if (beam->touching) {
        touching = 1;
        normal = beam->hit_normal;
        solid = 1;
        beam->length = beam->hit_length;
        hit_object = beam->hit_object;
    } else if (beam->hit_length < beam->length) {
        Vec3 start;
        Tag tag;
        float distance;

        AddScaled(&start, &beam->muzzle, &beam->frame.forward, beam->hit_length);
        searched = 1;
        if (func_10C770(&distance, &normal, &tag, &start, &beam->frame.forward, D_001F599C, 0, beam->length - beam->hit_length)) {
            solid = 1;
            touching = 1;
            beam->touching = 1;
            beam->hit_length = beam->length = beam->hit_length + distance;
            beam->hit_normal = normal;
            beam->hit_object = 0;
            AddScaled(&beam->hit_point, &start, &beam->frame.forward, distance);
        }
        beam->hit_direction = beam->frame.forward;
    }

    Object *crossed[32];
    unsigned int crossed_count = 0;
    {
        int count = Gather(&beam->muzzle, &beam->frame.forward, 0x68, 0, beam->length);
        Node **end = D_0021C548 + count;
        Node **p = D_0021C548;

        for (; p != end; p++) {
            Node *node = *p;
            int is_object = node->kind == 2;

            if (is_object && node->object->type->hit && !(node->object->type->definition->flags & 0x40)) {
                if (crossed_count < 32)
                    crossed[crossed_count++] = node->object;
            } else if (searched || is_object) {
                int mesh;
                Shapes *shapes;
                Object *object = GetShapes(node, &mesh, &shapes);
                int found = 0;

                if (mesh != 0) {
                    Tag tag;

                    found = func_10CEA8(&beam->length, &normal, &tag, &beam->muzzle, &beam->frame.forward, mesh, object, 0, beam->length);
                } else if (shapes != 0) {
                    found = func_01E748(&beam->length, beam->length, &normal, &beam->muzzle, &beam->frame.forward, shapes->items, shapes->count, object);
                }
                if (found) {
                    solid = 1;
                    touching = 1;
                    beam->touching = 1;
                    hit_object = 0;
                    if (is_object)
                        hit_object = node->object;
                    beam->hit_object = hit_object;
                    beam->hit_normal = normal;
                    beam->hit_length = beam->length;
                    AddScaled(&beam->hit_point, &beam->muzzle, &beam->frame.forward, beam->length);
                }
            }
        }
    }

    State *state = gadget->state;
    Player *player = state->player;
    Vec3 end;
    Vec3 spare; /* unused; the retail frame reserves these 16 bytes */
    Object *hits[32];
    unsigned int hit_count = 0;
    int type = GetHitType(wide);

    if (wide) {
        Object **p = crossed;
        Object **last = p + crossed_count;

        for (; p != last; p++) {
            Object *object = *p;
            float distance;

            if (Cast(GetModel(object), object, &distance, &end, &beam->muzzle, &beam->frame.forward, beam->length)) {
                Vec3 point;

                AddScaled(&point, &beam->muzzle, &beam->frame.forward, distance);
                int result = Attack(player, object, type, 0x7D, &point, &beam->frame.forward);
                if (settings->sparks)
                    func_171BB8(beam, &point, 1, settings->spark_size, distance);
                func_171CC8(beam, distance, &point, &end, settings, split);
                if (result == 3) {
                    Finish(object);
                    if (split)
                        func_171FA0(beam, &point);
                } else if (hit_count < 32) {
                    hits[hit_count++] = object;
                }
            }
        }
    } else {
        if (crossed_count != 0) {
            const Vec3 *from = &beam->muzzle;
            const Vec3 *direction = &beam->frame.forward;

            do {
            float distance = beam->length;
            Object **nearest = 0;
            Object **p = crossed;
            Object **last = p + crossed_count;

            for (; p != last; p++) {
                if (Cast(GetModel(*p), *p, &distance, &end, from, direction, distance))
                    nearest = p;
            }
            if (nearest == 0)
                break;
            Object *object = *nearest;
            Vec3 point;

            AddScaled(&point, &beam->muzzle, &beam->frame.forward, distance);
            int result = Attack(player, object, type, 0x6D, &point, &beam->frame.forward);
            if (result != 3) {
                touching = 1;
                solid = 0;
                hit_object = 0;
                beam->length = distance;
                normal = end;
                if (hit_count < 32)
                    hits[hit_count++] = object;
                break;
            }
            Vec3 back;

            Negate(&back, &beam->frame.forward);
            if (settings->sparks)
                func_171BB8(beam, &point, 5, settings->spark_size, distance);
            func_171CC8(beam, distance, &point, &back, settings, split);
            if (wide)
                Finish(object);
            if (split)
                func_171FA0(beam, &point);
            crossed_count--;
            *nearest = crossed[crossed_count];
            } while (crossed_count != 0);
        }
    }

    if (touching) {
        AddScaled(&end, &beam->muzzle, &beam->frame.forward, beam->length);
        beam->pulse += 1.25f;
        if (settings->sparks)
            func_171950(beam, settings->spark_size, &end, &normal, beam->length);
        func_171CC8(beam, beam->length, &end, &normal, settings, split);
        if (solid && (hit_object == 0 || IsStatic(hit_object)))
            LeaveMark(settings, &end, &normal, previous, hit_object);
    }

    if (func_067940(player))
        func_11C388(&end, func_037B90(), &D_002107C8);
    else
        end = beam->muzzle;
    {
        Object *nearby[8];
        int count = func_01ABE8(nearby, 8, &end, 0x169, 0x101, 0xAE3E, 1, settings->radius);
        Object **p = nearby;
        Object **last = p + count;

        Object **next;

        for (; p != last; p = next) {
            Object *object = *p;

            next = p + 1;

            if ((GetFlags(object) & 0x2F) != 1)
                continue;
            if (!GetClass(object)->hit)
                continue;
            if (GetDefinition(object)->flags & 0x40)
                continue;
            for (unsigned int i = 0; i != hit_count; i++) {
                if (object == hits[i])
                    goto next;
            }
            if (Attack(player, object, type, 0x85, &end, &beam->frame.forward) == 3) {
                if (wide)
                    Finish(object);
            } else if (hit_count < 32) {
                hits[hit_count++] = object;
            }
        next:;
        }
    }

    if (settings->side > 0.0f) {
        float side = settings->side;

        for (int i = 2; i != 0; i--) {
            AddScaled(&end, &beam->muzzle, &beam->frame.right, side);
            int count = Gather(&end, &beam->frame.forward, 0x169, 0x101, beam->length);
            Node **last = D_0021C548 + count;
            Node **p = D_0021C548;
            unsigned int first = hit_count;

            for (; p != last; p++) {
                Object *object = GetObject(*p);
                Vec3 side_normal;
                float distance;

                if ((GetFlags(object) & 0x2F) != 1)
                    continue;
                if (!GetClass(object)->hit)
                    continue;
                if (GetDefinition(object)->flags & 0x40)
                    continue;
                if (Cast(GetModel(object), object, &distance, &side_normal, &end, &beam->frame.forward, beam->length)) {
                    if (hit_count < 32)
                        hits[hit_count++] = object;
                }
            }
            Object **q = hits + first;
            Object **q_last = hits + hit_count;
            for (; q != q_last; q++) {
                Object *object = *q;

                if (Attack(player, object, type, 0x85, &end, &beam->frame.forward) == 3 && wide)
                    Finish(object);
            }
            side = -side;
        }
    }
}
