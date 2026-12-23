/* RAC5 role
 * Symbol: func_0CDF98
 * Name: UpdateOrbitingPieces
 * Kind: descriptive
 * Subsystem: Multiplayer / Effects
 * Confidence: medium
 * Behavior: Updates the small pieces of an effect that belongs to an object.
 *   In mode 0 each piece turns around the owner and is drawn next to it, and
 *   it is removed from the list when the owner is gone. In mode 1 each piece
 *   flies on a curve from its start point, past the owner, to the target
 *   object while a timer runs down. In mode 2 the pieces stay where they are
 *   placed and their colour fades out with the timer. Pieces are only drawn
 *   for the views whose camera is within 12 units of the owner on every axis.
 * Evidence: LEVEL_16 0x0CCD08 hands this function to a queued command as its
 *   second callback, together with 0x0CE458. func_102300 turns a vector about
 *   an axis, func_0CD248 fills a position from a piece and func_0CE578 draws
 *   one point with a colour and a size. The two flag bits of the owner that
 *   end mode 0 and the object that owns the effect are not identified.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0CDF98; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0CDF98 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float stepSin;
    float stepCos;
    Vec3 start;
    Vec3 world;
    Vec3 local;
    Vec3 axis;
} Piece;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x28];
    unsigned int flags;
} Object;

typedef struct {
    float height;
    char pad04[0xC];
    float spin;
    float fadeTime;
    float opacity;
    float travelTime;
} Config;

typedef struct Effect {
    char pad00[4];
    struct Effect *next;
    Piece *pieces;
    unsigned short first;
    unsigned short count;
    char pad10[4];
    int mode;
    Object *target;
    unsigned int color;
    float timer;
    float phase;
    float targetHeight;
    Object *owner;
    Config *config;
} Effect;

extern void func_000BF0(int view);
extern Object *func_000E40(void);
extern unsigned int func_1981B8(float value);
extern void func_102300(float *out, float *in, float *axis, float angle);
extern void func_0CD248(Vec3 *out, Piece *piece, Object *camera, Object *owner, float phase);
extern void func_0CE578(unsigned int views, float scale, unsigned int color, const Vec3 *position);

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static inline void Turn(Piece *piece)
{
    float s = piece->stepSin;
    float c = piece->stepCos;
    float y = piece->y;
    float x = piece->x;

    piece->y = c * y - s * x;
    piece->x = c * x + s * y;
}

static inline void Curve(Vec3 *out, const Vec3 *a, const Vec3 *b, const Vec3 *c, float t)
{
    float u = 1.0f - t;
    float uu = u * u;
    float tt = t * t;

    out->x = a->x * uu + 2.0f * b->x * u * t + c->x * tt;
    out->y = a->y * uu + 2.0f * b->y * u * t + c->y * tt;
    out->z = a->z * uu + 2.0f * b->z * u * t + c->z * tt;
}

void func_0CDF98(Effect *effect)
{
    Config *config = effect->config;
    Effect *group = effect->next;
    unsigned int views;
    unsigned int view;

    if (effect->mode == 1) {
        if (effect->timer != 0.0f) {
            effect->timer -= 1.0f;
        }
    } else if (effect->mode == 2) {
        if (effect->timer > 0.0f) {
            float ratio = effect->timer / config->fadeTime;

            effect->color = (func_1981B8(ratio * config->opacity) << 24) | (effect->color & 0xFFFFFF);
            effect->timer -= 1.0f;
        }
    }
    views = 0;
    for (view = 0; view < 2; view++) {
        Object *camera;

        func_000BF0(view);
        camera = func_000E40();
        if (__builtin_fabsf(camera->pos.x - effect->owner->pos.x) < 12.0f
            && __builtin_fabsf(camera->pos.y - effect->owner->pos.y) < 12.0f
            && __builtin_fabsf(camera->pos.z - effect->owner->pos.z) < 12.0f) {
            views |= 1 << view;
        }
    }
    for (; group != effect; group = group->next) {
        Piece *first = group->pieces + group->first;
        Piece *end = first + group->count;
        Piece *piece = first;

        do {
            if (effect->mode == 0) {
                if (effect->owner == 0 || (effect->owner->flags & 6)) {
                    if (piece == first) {
                        first++;
                        piece = first;
                    } else {
                        end--;
                        *piece = *end;
                    }
                    continue;
                }
                Turn(piece);
                piece->local.y -= config->height;
                func_102300(&piece->local.x, &piece->local.x, &piece->axis.x, config->spin);
                piece->local.y += config->height;
                Copy(&piece->world, &piece->local);
                if (views) {
                    Vec3 position;

                    func_0CD248(&position, piece, 0, effect->owner, effect->phase);
                    func_0CE578(views, 0.5f, effect->color, &position);
                }
            } else if (effect->mode == 1) {
                Vec3 middle;
                Vec3 target;
                float t = 1.0f - effect->timer / config->travelTime;

                Sub(&middle, &effect->owner->pos, &piece->start);
                Scale(&middle, &middle, 0.5f);
                Add(&middle, &middle, &piece->start);
                Add(&middle, &middle, &piece->axis);
                Copy(&target, &effect->target->pos);
                target.y += effect->targetHeight;
                Curve(&piece->world, &piece->start, &middle, &target, t);
                Sub(&piece->local, &piece->world, &effect->owner->pos);
                if (views) {
                    func_0CE578(views, 1.0f, effect->color, &piece->world);
                }
            } else if (effect->mode == 2) {
                func_000BF0(0);
                func_0CD248(&piece->world, piece, func_000E40(), effect->owner, effect->phase);
                Turn(piece);
            }
            piece++;
        } while (piece != end);
        group->count = end - first;
        group->first = first - group->pieces;
    }
}
