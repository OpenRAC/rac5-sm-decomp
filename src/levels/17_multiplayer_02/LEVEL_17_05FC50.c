/* RAC5 role
 * Symbol: func_05FC50
 * Name: UpdateBeamSegment
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: medium
 * Behavior: Advances one segment of a segmented beam. The sideways offset
 *   drifts between random targets, holds and drifts again; the phase timer
 *   then drives appearing, waiting for its turn (from both ends, from the
 *   middle or from the start), and finishing. Returns 1 when the segment is
 *   done and stores its last offset in the owner.
 * Evidence: The caller 0x06E480 loops over 40-byte segments between two end
 *   points, computes the same blended offsets and calls this function with the
 *   frame time. The timer rate is the segment count of the style record, and
 *   the order field at 0x24 selects the comparison with the head index at
 *   owner + 0x33. The names of the phases are inferred.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x05FC50; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x05FC50 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    unsigned int count_00;
    char pad_04[0x20];
    int order_24;
    char pad_28[4];
    float rangeY_2C;
    float rangeX_30;
    float minHold_34;
    float maxHold_38;
    float minRate_3C;
    float maxRate_40;
} Style;

typedef struct {
    char pad_00[8];
    float time_08;
    Vec2 from_0C;
    Vec2 to_14;
    float blend_1C;
    float rate_20;
    unsigned char phase_24;
    signed char index_25;
    unsigned char nextPhase_26;
    signed char drifting_27;
} Segment;

typedef struct {
    char pad_00[0x20];
    Style *style_20;
    char pad_24[4];
    Vec2 offset_28;
    char pad_30;
    unsigned char step_31;
    char pad_32;
    signed char head_33;
} Owner;

extern int rand(void);
extern double floor(double x);
extern double func_18A428(float x);
extern unsigned int func_18A068(double x);

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float span = hi - lo;

    return lo + span * Random();
}

static __inline__ void Copy(Vec2 *d, Vec2 *s)
{
    d->x = s->x;
    d->y = s->y;
}

static __inline__ void Advance(Segment *s, float step)
{
    s->time_08 += step;
    if (s->time_08 > 1.0f) {
        s->time_08 = 1.0f;
    }
}

static __inline__ float OffsetX(Segment *s)
{
    if (s->drifting_27 > 0) {
        return (s->to_14.x - s->from_0C.x) * s->blend_1C + s->from_0C.x;
    }
    return s->from_0C.x;
}

static __inline__ float OffsetY(Segment *s)
{
    if (s->drifting_27 > 0) {
        return (s->to_14.y - s->from_0C.y) * s->blend_1C + s->from_0C.y;
    }
    return s->from_0C.y;
}

static __inline__ void Drift(Segment *s, Style *e)
{
    if (s->drifting_27 == 1) {
        s->blend_1C += s->rate_20;
        if (s->blend_1C > 1.0f) {
            s->blend_1C = 1.0f;
        }
        if (s->blend_1C == 1.0f) {
            Copy(&s->from_0C, &s->to_14);
            s->rate_20 = RandomRange(e->minRate_3C, e->maxRate_40);
            s->to_14.x = RandomRange(-e->rangeX_30, e->rangeX_30);
            s->to_14.y = RandomRange(-e->rangeY_2C, e->rangeY_2C);
            s->blend_1C = RandomRange(e->minHold_34, e->maxHold_38);
            if (s->blend_1C <= 0.0f) {
                s->drifting_27 = 1;
                s->blend_1C = 1.0f;
            } else {
                s->drifting_27 = 0;
            }
        }
    } else if (s->drifting_27 == 0) {
        s->blend_1C -= 0.033333335f;
        if (s->blend_1C <= 0.0f) {
            s->blend_1C = 0.0f;
            s->drifting_27 = 1;
        }
    }
}

int func_05FC50(Owner *o, Segment *s, float dt)
{
    Style *e = o->style_20;
    int start;

    Drift(s, e);
    if (s->phase_24 == 0) {
        s->time_08 += dt * e->count_00;
        if (s->time_08 >= 1.0f) {
            o->step_31 = func_18A068(floor(func_18A428(s->time_08)));
            s->time_08 = 1.0f;
            s->phase_24 = 2;
        }
    } else if (s->phase_24 == 1) {
        s->time_08 += dt * e->count_00;
        if (s->time_08 >= 1.0f) {
            o->step_31 = func_18A068(floor(func_18A428(s->time_08)));
            s->time_08 = 1.0f;
            s->phase_24 = 2;
        }
    } else if (s->phase_24 == 5) {
        Advance(s, dt);
        if (s->time_08 == 1.0f) {
            s->time_08 = 1.0f;
            s->phase_24 = 2;
            o->step_31++;
        }
    } else if (s->phase_24 == 2) {
        if (o->head_33 < 0) {
            return 0;
        }
        start = 0;
        if (e->order_24 == 2) {
            if (o->head_33 == s->index_25 || o->head_33 == e->count_00 - s->index_25 - 1) {
                start = 1;
            }
        } else if (e->order_24 == 3) {
            if (s->index_25 == (e->count_00 >> 1) + o->head_33 || s->index_25 == (e->count_00 >> 1) - o->head_33 - 1) {
                start = 1;
            }
        } else {
            if (o->head_33 >= s->index_25) {
                start = 1;
            }
        }
        if (start) {
            s->phase_24 = s->nextPhase_26;
            s->time_08 = 0.0f;
        }
        return 0;
    } else if (s->phase_24 == 6) {
        Advance(s, dt);
        if (s->time_08 == 1.0f) {
            return 1;
        }
    } else if (s->phase_24 == 3) {
        Advance(s, dt * e->count_00);
        if (s->time_08 == 1.0f) {
            o->step_31 = 1;
            o->offset_28.x = OffsetX(s);
            o->offset_28.y = OffsetY(s);
            return 1;
        }
    } else if (s->phase_24 == 4) {
        Advance(s, dt * e->count_00);
        if (s->time_08 == 1.0f) {
            return 1;
        }
    } else if (s->phase_24 == 7) {
        return 1;
    }
    return 0;
}
