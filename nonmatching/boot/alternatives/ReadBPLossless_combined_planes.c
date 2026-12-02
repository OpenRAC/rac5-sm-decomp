/*
 * USA boot 0x01EB3870. Decode the lossless residual coefficients from an
 * LSB-first bit stream. Coefficient zero is supplied separately by the caller.
 *
 * Combined magnitude pass. The pinned USA boot link emits 1864 of 2936
 * bytes and first differs at +0x0. This form shares the two bit-plane paths
 * and uses aggregate zero initialization, which emits a call to memset.
 */
typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int remaining;
} LosslessBits;

typedef union {
    short coefficient[64];
    unsigned int pair[32];
} LosslessBlock;

/* The reader's three live fields stay local throughout a bit-plane pass. */
#define TAKE_BITS(width_) \
    __extension__ ({ \
        unsigned int width_in_bits = (width_); \
        unsigned int value = bits; \
        if (remaining < width_in_bits) { \
            unsigned int word = *next++; \
            value |= word << remaining; \
            bits = word >> (width_in_bits - remaining); \
            remaining += 32 - width_in_bits; \
        } else { \
            bits >>= width_in_bits; \
            remaining -= width_in_bits; \
        } \
        value & ((1U << width_in_bits) - 1); \
    })

void ReadBPLossless(LosslessBlock *output, LosslessBits *stream)
{
    LosslessBlock block = {{0}};
    unsigned int bits = stream->bits;
    const unsigned int *next = stream->next;
    unsigned int remaining = stream->remaining;
    /* A split appends three group descriptors. Deferred coefficients go
       before the original six entries, to be visited on the next plane. */
    unsigned char work[80];
    unsigned char *head = work + 64;
    unsigned char *tail = head + 6;
    unsigned int width = TAKE_BITS(4);
    unsigned int magnitude = width ? 1U << (width - 1) : 0;

    head[0] = 4 * 4;
    head[1] = 24 * 4;
    head[2] = 44 * 4;
    head[3] = 1 * 4 + 3;
    head[4] = 2 * 4 + 3;
    head[5] = 3 * 4 + 3;

    while (magnitude != 0) {
        unsigned char *entry = head;
        --width;
        while (entry < tail) {
            unsigned int descriptor = *entry;
            unsigned int index = descriptor >> 2;
            unsigned int type = descriptor & 3;

            if (descriptor == 0 || !TAKE_BITS(1)) {
                ++entry;
                continue;
            }
            if (type == 1) {
                *entry = index * 4 + 2;
                *tail++ = (index + 4) * 4 + 2;
                *tail++ = (index + 8) * 4 + 2;
                *tail++ = (index + 12) * 4 + 2;
                continue;
            }
            if (type == 3) {
                unsigned int value = magnitude | TAKE_BITS(width);
                block.coefficient[index] = TAKE_BITS(1) ? -(int)value : (int)value;
                *entry++ = 0;
                continue;
            }
            if (type == 0)
                *entry = (index + 4) * 4 + 1;
            else
                *entry++ = 0;

            if (TAKE_BITS(1))
                *--head = index * 4 + 3;
            else {
                unsigned int value = magnitude | TAKE_BITS(width);
                block.coefficient[index] = TAKE_BITS(1) ? -(int)value : (int)value;
            }

            if (TAKE_BITS(1))
                *--head = (index + 1) * 4 + 3;
            else {
                unsigned int value = magnitude | TAKE_BITS(width);
                block.coefficient[index + 1] = TAKE_BITS(1) ? -(int)value : (int)value;
            }

            if (TAKE_BITS(1))
                *--head = (index + 2) * 4 + 3;
            else {
                unsigned int value = magnitude | TAKE_BITS(width);
                block.coefficient[index + 2] = TAKE_BITS(1) ? -(int)value : (int)value;
            }

            if (TAKE_BITS(1))
                *--head = (index + 3) * 4 + 3;
            else {
                unsigned int value = magnitude | TAKE_BITS(width);
                block.coefficient[index + 3] = TAKE_BITS(1) ? -(int)value : (int)value;
            }
        }
        magnitude >>= 1;
    }

    stream->remaining = remaining;
    stream->bits = bits;
    stream->next = next;

    output->coefficient[1] = block.coefficient[1];
    output->pair[1] = block.pair[2];
    output->pair[2] = block.pair[4];
    output->pair[3] = block.pair[6];
    output->pair[4] = block.pair[1];
    output->pair[5] = block.pair[3];
    output->pair[6] = block.pair[5];
    output->pair[7] = block.pair[7];
    output->pair[8] = block.pair[12];
    output->pair[9] = block.pair[22];
    output->pair[10] = block.pair[8];
    output->pair[11] = block.pair[10];
    output->pair[12] = block.pair[13];
    output->pair[13] = block.pair[23];
    output->pair[14] = block.pair[9];
    output->pair[15] = block.pair[11];
    output->pair[29] = block.pair[21];
    output->pair[30] = block.pair[29];
    output->pair[16] = block.pair[14];
    output->pair[31] = block.pair[31];
    output->pair[17] = block.pair[16];
    output->pair[18] = block.pair[24];
    output->pair[19] = block.pair[26];
    output->pair[20] = block.pair[15];
    output->pair[21] = block.pair[17];
    output->pair[22] = block.pair[25];
    output->pair[23] = block.pair[27];
    output->pair[24] = block.pair[18];
    output->pair[25] = block.pair[20];
    output->pair[26] = block.pair[28];
    output->pair[27] = block.pair[30];
    output->pair[28] = block.pair[19];
}
