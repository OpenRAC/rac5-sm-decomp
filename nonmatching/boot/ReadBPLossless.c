/*
 * USA boot 0x01EB3870. Decode the lossless residual coefficients from an
 * LSB-first bit stream. Coefficient zero is supplied separately by the caller.
 *
 * Pinned USA boot link emits 2864 of 2936 bytes. The first differing word
 * is at +0x0, where the stack frames differ. Reopen by recovering the
 * original local coefficient and descriptor layout with the two passes.
 */
typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int remaining;
} LosslessBits;

typedef unsigned int LosslessQuadword __attribute__((mode(TI)));

typedef union {
    short coefficient[64];
    unsigned int pair[32];
} LosslessBlock;

typedef union {
    LosslessQuadword quadword[8];
    LosslessBlock values;
} LosslessWorkBlock;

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
    LosslessWorkBlock block;
    unsigned int bits = stream->bits;
    const unsigned int *next = stream->next;
    unsigned int remaining = stream->remaining;
    /* A split appends three group descriptors. Deferred coefficients go
       before the original six entries, to be visited on the next plane. */
    unsigned char work[80];
    unsigned char *head = work + 64;
    unsigned char *tail = head + 6;
    unsigned int width;
    unsigned int magnitude;

    block.quadword[0] = 0;
    block.quadword[1] = 0;
    block.quadword[2] = 0;
    block.quadword[3] = 0;
    block.quadword[4] = 0;
    block.quadword[5] = 0;
    block.quadword[6] = 0;
    block.quadword[7] = 0;
    width = TAKE_BITS(4);
    magnitude = width ? 1U << (width - 1) : 0;

    head[0] = 4 * 4;
    head[1] = 24 * 4;
    head[2] = 44 * 4;
    head[3] = 1 * 4 + 3;
    head[4] = 2 * 4 + 3;
    head[5] = 3 * 4 + 3;

    while (magnitude > 1) {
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
                block.values.coefficient[index] = TAKE_BITS(1) ? -(int)value : (int)value;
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
                block.values.coefficient[index] = TAKE_BITS(1) ? -(int)value : (int)value;
            }

            if (TAKE_BITS(1))
                *--head = (index + 1) * 4 + 3;
            else {
                unsigned int value = magnitude | TAKE_BITS(width);
                block.values.coefficient[index + 1] = TAKE_BITS(1) ? -(int)value : (int)value;
            }

            if (TAKE_BITS(1))
                *--head = (index + 2) * 4 + 3;
            else {
                unsigned int value = magnitude | TAKE_BITS(width);
                block.values.coefficient[index + 2] = TAKE_BITS(1) ? -(int)value : (int)value;
            }

            if (TAKE_BITS(1))
                *--head = (index + 3) * 4 + 3;
            else {
                unsigned int value = magnitude | TAKE_BITS(width);
                block.values.coefficient[index + 3] = TAKE_BITS(1) ? -(int)value : (int)value;
            }
        }
        magnitude >>= 1;
    }

    /* The last plane carries signs and no lower magnitude bits. */
    if (magnitude == 1) {
        unsigned char *entry = head;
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
                block.values.coefficient[index] = TAKE_BITS(1) ? -1 : 1;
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
                block.values.coefficient[index] = TAKE_BITS(1) ? -1 : 1;
            }

            if (TAKE_BITS(1))
                *--head = (index + 1) * 4 + 3;
            else {
                block.values.coefficient[index + 1] = TAKE_BITS(1) ? -1 : 1;
            }

            if (TAKE_BITS(1))
                *--head = (index + 2) * 4 + 3;
            else {
                block.values.coefficient[index + 2] = TAKE_BITS(1) ? -1 : 1;
            }

            if (TAKE_BITS(1))
                *--head = (index + 3) * 4 + 3;
            else {
                block.values.coefficient[index + 3] = TAKE_BITS(1) ? -1 : 1;
            }
        }
    }

    stream->remaining = remaining;
    stream->bits = bits;
    stream->next = next;

    output->coefficient[1] = block.values.coefficient[1];
    output->pair[1] = block.values.pair[2];
    output->pair[2] = block.values.pair[4];
    output->pair[3] = block.values.pair[6];
    output->pair[4] = block.values.pair[1];
    output->pair[5] = block.values.pair[3];
    output->pair[6] = block.values.pair[5];
    output->pair[7] = block.values.pair[7];
    output->pair[8] = block.values.pair[12];
    output->pair[9] = block.values.pair[22];
    output->pair[10] = block.values.pair[8];
    output->pair[11] = block.values.pair[10];
    output->pair[12] = block.values.pair[13];
    output->pair[13] = block.values.pair[23];
    output->pair[14] = block.values.pair[9];
    output->pair[15] = block.values.pair[11];
    output->pair[29] = block.values.pair[21];
    output->pair[30] = block.values.pair[29];
    output->pair[16] = block.values.pair[14];
    output->pair[31] = block.values.pair[31];
    output->pair[17] = block.values.pair[16];
    output->pair[18] = block.values.pair[24];
    output->pair[19] = block.values.pair[26];
    output->pair[20] = block.values.pair[15];
    output->pair[21] = block.values.pair[17];
    output->pair[22] = block.values.pair[25];
    output->pair[23] = block.values.pair[27];
    output->pair[24] = block.values.pair[18];
    output->pair[25] = block.values.pair[20];
    output->pair[26] = block.values.pair[28];
    output->pair[27] = block.values.pair[30];
    output->pair[28] = block.values.pair[19];
}
