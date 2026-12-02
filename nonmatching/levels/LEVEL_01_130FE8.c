/*
 * USA LEVEL_01.REL 0x130FE8 through 0x131274 (exclusive).
 * Pinned -O2 -G0 isolated link: 640 of 652 bytes by size,
 * 161 differing words, first differing word at +0x0.
 * Compare a record-pointer loop with two adjacent input points against the
 * compiler's current index/preheader and block-copy lowering.
 */
/* Expands overlapping input points into strips of six output vertices. */
typedef struct {
    float position[3];
    unsigned int extra[5];
} StripPoint;

typedef struct {
    float weight;
    float edge;
    unsigned int prefix[2];
    float channels[4];
    float position[3];
    unsigned int suffix;
} StripVertex;

static __inline__ void write_vertex(StripVertex *vertex, const StripPoint *point,
                                    float weight, float edge, float c0, float c1,
                                    float c2, float c3)
{
    vertex->channels[0] = c0;
    vertex->channels[1] = c1;
    vertex->channels[2] = c2;
    vertex->channels[3] = c3;
    vertex->position[0] = point->position[0];
    vertex->position[1] = point->position[1];
    vertex->weight = weight;
    vertex->position[2] = point->position[2];
    vertex->edge = edge;
}

void func_130FE8(StripVertex *output, const StripPoint *points, unsigned int segments,
                 unsigned char high_channel, unsigned short packed_channels,
                 float first_edge, float second_edge)
{
    float step = 1.0f / (float)segments;
    float weight = 1.0f;
    unsigned int limit = segments * 2;
    unsigned int i = 0;

    if (limit != 0) {
        unsigned short packed = packed_channels | (high_channel << 12);
        float c0 = (float)(packed & 15) * 16.0f;
        float c1 = (float)((packed >> 4) & 15) * 16.0f;
        float c2 = (float)((packed >> 8) & 15) * 16.0f;
        float c3 = (float)(packed >> 12) * 8.0f;

        do {
            float next_weight = weight - step;

            write_vertex(output, points, weight, second_edge, c0, c1, c2, c3);
            write_vertex(output + 1, points + 1, weight, first_edge, c0, c1, c2, c3);
            write_vertex(output + 2, points + 2, next_weight, second_edge, c0, c1, c2, c3);
            output[3] = output[1];
            output[4] = output[2];
            write_vertex(output + 5, points + 3, next_weight, first_edge, c0, c1, c2, c3);
            weight = next_weight;
            points += 2;
            output += 6;
            i += 2;
        } while (i < limit);
    }
}
