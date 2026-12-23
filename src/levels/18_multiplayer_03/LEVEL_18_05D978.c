/* RAC5 role
 * Symbol: func_05D978
 * Name: UpdateAndDrawSegmentedRibbon
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Batch callback of a segmented ribbon between two points. It
 *   computes the control point and the plane of the curve, and derives the
 *   time step, the direction and the current edge from the state of the ribbon
 *   and its show or hide order. It then advances every segment, removes the
 *   finished ones and remembers the offsets where the ribbon is cut, and
 *   writes the triangle strip of the remaining segments, either as one strip
 *   or as two joined parts. At the end it closes the strip with repeated
 *   vertices. Returns the number of vertices, or 0 when the two points
 *   coincide or no segment is left.
 * Evidence: LEVEL_01:0x06E420 registers this address with a record size of
 *   40, the step of the segment loop. func_05ED70 is the accepted update of
 *   one segment and func_05F2A0 the accepted evaluation of its limits;
 *   func_05F398 writes the vertices of a segment of a joined ribbon, and reads
 *   the same fields. LEVEL_01:0x06DF88 creates the segments with the same
 *   orders.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x05D978; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x05D978 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float s;
    float t;
    float q;
    float pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    unsigned int count;
    float width;
    float bend;
    float middle;
    char pad_10[4];
    float hold_time;
    float show_time;
    float hide_time;
    int show_order;
    int hide_order;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
} RibbonStyle;

typedef struct {
    float start;
    float end;
    float time;
    Vec2 from;
    Vec2 to;
    float blend;
    float rate;
    unsigned char phase;
    signed char index;
    unsigned char next_phase;
    signed char moving;
} Segment;

typedef struct {
    float start;
    float end;
    int alpha;
    float position;
} Range;

typedef struct SegmentList {
    struct SegmentList *previous;
    struct SegmentList *next;
    Segment *segments;
    unsigned short first;
    unsigned short count;
} SegmentList;

typedef struct {
    SegmentList list;
    char pad_10[4];
    const Vec3 *start;
    const Vec3 *end;
    const Vec3 *offset;
    const RibbonStyle *style;
    char pad_24[4];
    Vec2 tail;
    signed char state;
    unsigned char step;
    unsigned char count;
    signed char head;
    signed char joined;
    char pad_35;
    signed char first;
    signed char last;
} Ribbon;

extern struct { int value; } D_001A3934;
extern Vertex D_001EC6B8[2];
extern Vertex *D_001EC718;
extern Vertex D_001EC720[2];

extern void *memset(void *p, int c, unsigned int n);
extern float sqrtf(float x);
extern int func_05ED70(Ribbon *ribbon, Segment *segment, float step);
extern void func_05F2A0(const Ribbon *ribbon, const Segment *segment, float *start, float *end, int *alpha);
extern void func_05F398(const Ribbon *ribbon, const Segment *segment, Vertex *vertices, const Vec3 *side, const Vec3 *normal, unsigned char joined,
                        const float *start_position, const float *end_position, const int *alpha, const Vec2 *texture);
extern void func_05FFA0(const Ribbon *ribbon, const Segment *segment, Vertex *vertices, const Vec3 *side, const Vec3 *normal, const float *position,
                        const int *alpha, signed char row, const Vec2 *texture, unsigned char restart);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Cross(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static __inline__ unsigned char TryNormalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (length < 2.3841858e-07f)
        return 0;
    k = 1.0f / Sqrt(length);
    v->x = k * v->x;
    v->y = k * v->y;
    v->z = k * v->z;
    return 1;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (length < 2.3841858e-07f)
        return;
    k = 1.0f / Sqrt(length);
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static __inline__ void GetControl(Vec3 *out, const Vec3 *start, const Vec3 *end, const Vec3 *offset, const RibbonStyle *style)
{
    Sub(out, end, start);
    AddScaled(out, start, out, style->middle);
    AddScaled(out, out, offset, style->bend);
}

static __inline__ void Clear(Vec2 *v)
{
    memset(v, 0, sizeof(*v));
}

static __inline__ float OffsetX(const Segment *s)
{
    if (s->moving > 0)
        return (s->to.x - s->from.x) * s->blend + s->from.x;
    return s->from.x;
}

static __inline__ float OffsetY(const Segment *s)
{
    if (s->moving > 0)
        return (s->to.y - s->from.y) * s->blend + s->from.y;
    return s->from.y;
}

int func_05D978(Vertex *vertices, unsigned int capacity, Ribbon *ribbon, void *context)
{
    const RibbonStyle *style = ribbon->style;
    Vec3 side;
    Vec3 along;
    Vec3 normal;
    Vec2 texture;
    const Vec2 *shared;
    float step;
    signed char row;
    int hiding;
    signed char edge;
    int order;
    unsigned int used;
    Vertex *strip;
    SegmentList *list;

    D_001A3934.value = 0;
    GetControl(&side, ribbon->start, ribbon->end, ribbon->offset, style);
    Sub(&along, ribbon->end, ribbon->start);
    if (!TryNormalize(&along))
        return 0;
    Cross(&normal, &along, ribbon->offset);
    Normalize(&normal);

    Clear(&texture);
    shared = &texture;
    row = 0;
    hiding = 0;
    step = 0.0f;
    edge = -1;
    order = -1;
    if (ribbon->state == 0) {
        step = 1.0f / (style->show_time * 30.0f);
        order = style->show_order;
    } else if (ribbon->state == 2) {
        step = 1.0f / (style->hide_time * 30.0f);
        order = style->hide_order;
    } else if (ribbon->state == 1) {
        if (style->hold_time >= 0.0f)
            step = 1.0f / (style->hold_time * 30.0f);
    }

    if (order == 2) {
        step *= 0.5f;
        if (ribbon->state == 2) {
            hiding = 1;
            row = style->count - ribbon->count;
            edge = style->count - ribbon->head - 2;
        } else {
            unsigned int count = ribbon->count;

            edge = (count >> 1) - 2;
        }
    } else if (order == 3) {
        int half = style->count >> 1;
        unsigned int count = ribbon->count;
        int kept = count >> 1;

        step *= 0.5f;
        hiding = 1;
        row = style->count - count;
        if (ribbon->state == 2)
            edge = half - ribbon->head - 2;
        else
            edge = half + kept - 2;
    } else if (order == 1) {
        if (ribbon->state == 2) {
            hiding = 1;
            row = (style->count - ribbon->count) * 2;
        } else {
            edge = ribbon->count - 2;
        }
    }
    if (ribbon->joined == 1)
        used = ribbon->count * 2 + 6;
    else
        used = ribbon->count * 2 + 10;
    strip = vertices + 2;

    for (list = ribbon->list.next; list != &ribbon->list; list = list->next) {
        Segment *first;
        Segment *segment;
        Segment *end;

        if (used >= capacity) {
            list->count = 0;
            continue;
        }
        first = list->segments + list->first;
        end = first + list->count;
        segment = first;
        do {
            if (segment->index == edge) {
                texture.x = OffsetX(segment);
                texture.y = OffsetY(segment);
            }
            if (func_05ED70(ribbon, segment, step)) {
                ribbon->count--;
                if (ribbon->count == 0) {
                    list->count = 0;
                    ribbon->state = 3;
                    return 0;
                }
                if (hiding)
                    row += 2;
                if (order == 3) {
                    if (segment->index <= ribbon->last) {
                        int half;

                        ribbon->head++;
                        half = style->count >> 1;
                        ribbon->first = ribbon->head + half;
                        ribbon->last = half - ribbon->head - 1;
                        texture.x = OffsetX(segment);
                        texture.y = OffsetY(segment);
                        edge = -1;
                    } else {
                        ribbon->tail.x = OffsetX(segment);
                        ribbon->tail.y = OffsetY(segment);
                    }
                } else if (order == 2) {
                    if ((float)segment->index < (float)style->count * 0.5f) {
                        if (hiding)
                            row -= 2;
                        ribbon->head++;
                        ribbon->tail.x = OffsetX(segment);
                        ribbon->tail.y = OffsetY(segment);
                    }
                } else {
                    ribbon->head++;
                }
                used -= 2;
                if (segment == first) {
                    first++;
                    segment++;
                } else {
                    *segment = *--end;
                }
            } else {
                segment++;
            }
        } while (segment != end);

        if (ribbon->joined == 2)
            D_001EC718 = &strip[ribbon->count + 1];
        else
            D_001EC718 = 0;

        segment = first;
        do {
            Range range;

            range.start = segment->start;
            range.end = segment->end;
            range.alpha = style->alpha;

            func_05F2A0(ribbon, segment, &range.start, &range.end, &range.alpha);
            if (ribbon->joined == 1) {
                const Vec2 *offset = 0;
                unsigned char restart = 0;

                range.position = range.end;

                if (segment->index == 0) {
                    if (segment->phase == 3)
                        range.position = range.start;
                    else if (segment->phase == 1 && order == 3) /* the game tests this too, with the same result */
                        range.position = 0.0f;
                    else
                        range.position = 0.0f;
                    func_05FFA0(ribbon, segment, strip, &side, &normal, &range.position, &range.alpha, row, 0, 0);
                    range.position = range.end;
                } else if (order == 3) {
                    if (segment->index < style->count >> 1) {
                        if ((float)segment->index == (float)(style->count - ribbon->count) * 0.5f)
                            func_05FFA0(ribbon, segment, strip - 2, &side, &normal, &range.start, &range.alpha, row, &ribbon->tail, 1);
                    } else {
                        offset = shared;
                    }
                } else if (order == 1) {
                    if (ribbon->state == 2) {
                        if (segment->index == style->count - ribbon->count)
                            func_05FFA0(ribbon, segment, strip - 2, &side, &normal, &range.start, &range.alpha, row, &ribbon->tail, 0);
                    } else {
                        offset = shared;
                    }
                } else if (order == 2) {
                    if (ribbon->state == 2) {
                        if ((float)segment->index == (float)(style->count - ribbon->count) * 0.5f) {
                            func_05FFA0(ribbon, segment, strip - 2, &side, &normal, &range.start, &range.alpha, row, &ribbon->tail, 0);
                        } else if (segment->phase == 4) {
                            offset = shared;
                            restart = 1;
                        }
                    }
                }
                func_05FFA0(ribbon, segment, strip, &side, &normal, &range.position, &range.alpha, row, offset, restart);
            } else {
                int joined = segment->index > ribbon->last;
                const Vec2 *offset = 0;

                if (ribbon->state == 2) {
                    if (!joined && segment->index == edge + 1)
                        offset = shared;
                } else {
                    offset = shared;
                }
                func_05F398(ribbon, segment, strip, &side, &normal, joined, &range.start, &range.end, &range.alpha, offset);
            }
            segment++;
        } while (segment != end);
        list->first = first - list->segments;
        list->count = end - first;
    }

    if (ribbon->joined == 2) {
        signed char last = ribbon->count + 2;

        if (ribbon->count % 2) {
            strip[last] = strip[last - 1];
            strip[last + 1] = strip[last + 2];
        } else {
            Vertex *copy = D_001EC6B8;

            strip[last] = D_001EC6B8[0];
            copy++;
            copy[last + 1] = *copy; /* sic: this one goes past the spare vertices, not to the strip */
        }
    }
    {
        const Vertex *cap = D_001EC720;

        strip -= 2;
        strip[0] = D_001EC720[0];
        strip[1] = D_001EC720[0];
        cap++;
        strip[used - 2] = *cap;
        strip[used - 1] = *cap;
    }
    return used;
}
