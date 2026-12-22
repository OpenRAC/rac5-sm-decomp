/* RAC5 role
 * Symbol: func_06DF88
 * Name: UpdateSegmentEmitter
 * Kind: descriptive
 * Subsystem: Particles / Segment emitter
 * Confidence: medium
 * Behavior: Steps one emitter record through its states. State 0 creates
 *   segments with func_06F4B8 in the order given by the configured mode: all
 *   at once, one after another, from both ends, or outwards from the middle.
 *   State 1 adds one thirtieth to the timer and moves to state 2 when the
 *   configured duration is reached; state 2 chooses the segments to release,
 *   or sets state 3 when none was made.
 * Evidence: func_06F4B8 fills one segment with its time span, kind and
 *   random offsets, and sets state 3 itself when no segment is free. The first
 *   and second random offsets are exchanged with the record between
 *   neighbouring segments. The exact visual effect is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x06DF88; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x06DF88 */
typedef struct Cfg {
    unsigned int count;
    char pad04[0x10];
    float duration;
    char pad18[8];
    int mode;
    int kind;
} Cfg;

typedef struct Seg {
    char pad00[0xC];
    float f0C;
    float f10;
} Seg;

typedef struct Emitter {
    char pad00[0x20];
    Cfg *cfg;
    float time;
    float f28;
    float f2C;
    signed char state;
    unsigned char pending;
    unsigned char made;
    unsigned char next;
    unsigned char b34;
    unsigned char b35;
    unsigned char b36;
    unsigned char b37;
    unsigned char b38;
} Emitter;

extern Seg *func_06F4B8(Emitter *o, unsigned int idx, unsigned char flag);

void func_06DF88(Emitter *o)
{
    Cfg *c = o->cfg;
    Seg *first;
    Seg *second;
    Seg *seg;
    unsigned int s;
    unsigned int half;
    unsigned int mid;
    unsigned int count;
    unsigned int made;
    int i;
    float t;

    if (o->state == 0) {
        if (c->mode == 4) {
            for (i = c->count - 1; i >= 0; i--) {
                if (func_06F4B8(o, i, 2) == 0)
                    return;
            }
            o->time = 0;
            o->state = 1;
            o->made = (unsigned char)c->count;
        } else if (c->mode == 1) {
            if (o->pending != 0) {
                do {
                    if (o->made == c->count) {
                        o->time = 0;
                        o->state = 1;
                        return;
                    }
                    if (func_06F4B8(o, o->made, o->pending != 1 ? 2 : 0) == 0)
                        return;
                    o->pending--;
                    o->made++;
                } while (o->pending != 0);
            }
        } else if (c->mode == 2) {
            if (o->pending != 0) {
                if (o->made == c->count) {
                    o->b34 = 1;
                    o->state = 1;
                    o->time = 0;
                    return;
                }
                o->b34 = 2;
                s = o->made >> 1;
                o->b37 = s;
                first = func_06F4B8(o, s, 0);
                if (first == 0)
                    return;
                s = c->count - s - 1;
                o->b36 = s;
                second = func_06F4B8(o, s, 1);
                if (second == 0)
                    return;
                if ((float)s == (float)c->count * 0.5f) {
                    second->f0C = 0;
                    second->f10 = 0;
                }
                t = second->f0C;
                second->f0C = o->f28;
                o->f28 = t;
                t = second->f10;
                second->f10 = o->f2C;
                o->f2C = t;
                o->pending = 0;
                o->made += 2;
                if (o->made == c->count) {
                    first->f0C = first->f10 = 0.0f;
                }
            }
        } else if (c->mode == 3) {
            count = c->count;
            made = o->made;
            half = count >> 1;
            s = made >> 1;
            if (o->pending != 0) {
                if (o->made == c->count) {
                    o->state = 1;
                    o->time = 0;
                    return;
                }
                if (func_06F4B8(o, half + s, 0) == 0)
                    return;
                seg = func_06F4B8(o, half - s - 1, 1);
                if (seg == 0)
                    return;
                t = seg->f0C;
                seg->f0C = o->f28;
                o->f28 = t;
                t = seg->f10;
                seg->f10 = o->f2C;
                o->f2C = t;
                o->made += 2;
                o->pending = 0;
            }
        }
        if (c->mode == 0) {
            if (o->pending == 1) {
                for (s = 0; s < c->count; s++) {
                    if (func_06F4B8(o, s, 5) == 0)
                        return;
                }
                o->pending = 0;
                o->made = (unsigned char)c->count;
            } else {
                o->state = 1;
                o->time = 0;
            }
        }
    } else if (o->state == 1) {
        if (c->duration < 0.0f) {
            if (o->time == 0.0f)
                return;
        }
        o->time = o->time + 0.033333335f;
        if (c->duration <= o->time) {
            o->time = 0.0f;
            o->state = 2;
            o->pending = 1;
            o->next = 0;
        } else {
            return;
        }
    }
    if (o->state == 2) {
        if (o->made == 0)
            o->state = 3;
        if (c->kind == 4 || c->kind == 0) {
            o->next = (unsigned char)c->count;
        } else if (c->kind == 3) {
            mid = c->count >> 1;
            o->b34 = 2;
            o->b35 = 0;
            o->b36 = o->next + mid;
            o->b37 = mid - o->next - 1;
            o->b38 = (unsigned char)c->count - 1;
        }
    }
}
