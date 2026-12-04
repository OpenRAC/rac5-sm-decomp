/* USA LEVEL_01.REL, 0x06DF88. Add initial emitter segments and advance
 * the emitter state after the configured interval. */
typedef struct {
    unsigned int count;
    unsigned char reserved_04[0x10];
    float interval;
    unsigned char reserved_18[8];
    int mode;
    int kind;
} EmitterSettings;

typedef struct {
    unsigned char reserved_00[0xC];
    float offset_x, offset_y;
} EmitterSegment;

typedef struct {
    unsigned char reserved_00[0x20];
    EmitterSettings *settings;
    float elapsed;
    float offset_x, offset_y;
    signed char state;
    unsigned char pending, created, limit;
    unsigned char active_mode, position;
    unsigned char right, left, last;
} Emitter;

extern EmitterSegment *func_06F4B8(Emitter *, unsigned int, unsigned char);

static __inline__ void exchange_offsets(Emitter *emitter, EmitterSegment *segment)
{
    float offset = segment->offset_x;

    segment->offset_x = emitter->offset_x;
    emitter->offset_x = offset;
    offset = segment->offset_y;
    segment->offset_y = emitter->offset_y;
    emitter->offset_y = offset;
}

void func_06DF88(Emitter *emitter)
{
    EmitterSettings *settings = emitter->settings;

    if (emitter->state == 0) {
        if (settings->mode == 4) {
            int i;

            for (i = settings->count - 1; i >= 0; --i) {
                if (!func_06F4B8(emitter, i, 2))
                    return;
            }
            emitter->elapsed = 0.0f;
            emitter->state = 1;
            emitter->created = settings->count;
        } else if (settings->mode == 1) {
            while (emitter->pending) {
                if (emitter->created == settings->count) {
                    emitter->elapsed = 0.0f;
                    emitter->state = 1;
                    return;
                }
                if (!func_06F4B8(emitter, emitter->created, emitter->pending == 1 ? 0 : 2))
                    return;
                ++emitter->created;
                --emitter->pending;
            }
        } else if (settings->mode == 2 && emitter->pending) {
            unsigned int half = emitter->created >> 1;
            unsigned int other;
            EmitterSegment *segment, *opposite;

            if (emitter->created == settings->count) {
                emitter->state = 1;
                emitter->elapsed = 0.0f;
                emitter->active_mode = 1;
                return;
            }

            emitter->active_mode = 2;
            emitter->left = half;
            segment = func_06F4B8(emitter, half, 0);
            if (!segment)
                return;
            other = settings->count - half - 1;
            emitter->right = other;
            opposite = func_06F4B8(emitter, other, 1);
            if (!opposite)
                return;
            if ((float)other == (float)settings->count * 0.5f) {
                opposite->offset_x = 0.0f;
                opposite->offset_y = 0.0f;
            }
            exchange_offsets(emitter, opposite);
            emitter->pending = 0;
            emitter->created += 2;
            if (emitter->created == settings->count) {
                segment->offset_x = 0.0f;
                segment->offset_y = 0.0f;
            }
        } else if (settings->mode == 3 && emitter->pending) {
            unsigned int mid = settings->count >> 1;
            unsigned int distance = emitter->created >> 1;
            EmitterSegment *segment;

            if (emitter->created == settings->count) {
                emitter->state = 1;
                emitter->elapsed = 0.0f;
                return;
            }
            if (!func_06F4B8(emitter, mid + distance, 0))
                return;
            segment = func_06F4B8(emitter, mid - distance - 1, 1);
            if (!segment)
                return;
            exchange_offsets(emitter, segment);
            emitter->pending = 0;
            emitter->created += 2;
        }

        if (settings->mode == 0) {
            if (emitter->pending == 1) {
                unsigned int i;

                for (i = 0; i < settings->count; ++i) {
                    if (!func_06F4B8(emitter, i, 5))
                        return;
                }
                emitter->pending = 0;
                emitter->created = settings->count;
            } else {
                emitter->state = 1;
                emitter->elapsed = 0.0f;
            }
        }
    } else if (emitter->state == 1) {
        if (settings->interval < 0.0f && emitter->elapsed == 0.0f)
            return;
        emitter->elapsed += 1.0f / 30.0f;
        if (!(settings->interval <= emitter->elapsed))
            return;
        emitter->elapsed = 0.0f;
        emitter->state = 2;
        emitter->pending = 1;
        emitter->limit = 0;
    }

    if (emitter->state == 2) {
        if (!emitter->created)
            emitter->state = 3;
        if (settings->kind == 0 || settings->kind == 4) {
            emitter->limit = settings->count;
        } else if (settings->kind == 3) {
            unsigned int half = settings->count >> 1;
            int limit = emitter->limit;

            emitter->active_mode = 2;
            emitter->position = 0;
            emitter->right = limit + half;
            emitter->left = half - limit - 1;
            emitter->last = settings->count - 1;
        }
    }
}

/* Local linked comparison at LEVEL_01: 1124 of 1144 bytes, 176 differing words, first at +0x20.
 * Recover the original layout of the mode dispatch and the phase-two entry.
 */
