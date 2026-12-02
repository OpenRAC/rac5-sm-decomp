/* USA boot 0x01EAF900. Isolated pinned/pinned body 472 bytes.
 * First differing word at +0x0.
 * Recover the retail small-tail dispatch and alignment-specific unroll thresholds before
 * testing a target-supported C prefetch operation.
 */
/*
 * SCUS_976.15 RAD forward copy. Sizes below 24 bytes bypass the aligned
 * bulk paths. Wider copies share a tail after dispatch on both alignments.
 */
typedef unsigned long long CopyWord;
typedef unsigned int CopyQuad __attribute__((mode(TI)));

struct UnalignedWord {
    CopyWord value;
} __attribute__((packed));

struct UnalignedPair {
    CopyWord low;
    CopyWord high;
} __attribute__((packed));

union CopyPair {
    struct {
        CopyWord low;
        CopyWord high;
    } words;
    CopyQuad quad;
};

static __inline__ CopyQuad load_pair(const unsigned char *source)
{
    const struct UnalignedPair *pair = (const struct UnalignedPair *)source;
    union CopyPair data;
    data.words.high = pair->high;
    data.words.low = pair->low;
    return data.quad;
}

void radmemcpy(void *destination, const void *source, unsigned int count)
{
    unsigned char *out = destination;
    const unsigned char *in = source;

    if (count >= 24) {
        unsigned int alignment = (unsigned int)out & 3;
        if (alignment) {
            unsigned int head = 4 - alignment;
            count -= head;
            do {
                *out++ = *in++;
            } while (--head);
        }
        if ((unsigned int)out & 4) {
            struct Word32 {
                unsigned int value;
            } __attribute__((packed));
            *(unsigned int *)out = ((const struct Word32 *)in)->value;
            out += 4;
            in += 4;
            count -= 4;
        }
        if (((unsigned int)out & 15) == ((unsigned int)in & 15)) {
            if ((unsigned int)out & 8) {
                *(CopyWord *)out = *(const CopyWord *)in;
                out += 8;
                in += 8;
                count -= 8;
            }
            while (count >= 16) {
                *(CopyQuad *)out = *(const CopyQuad *)in;
                out += 16;
                in += 16;
                count -= 16;
            }
        } else if (((unsigned int)out & 15) == 0) {
            while (count >= 16) {
                *(CopyQuad *)out = load_pair(in);
                out += 16;
                in += 16;
                count -= 16;
            }
        } else if (((unsigned int)in & 7) == 0) {
            while (count >= 8) {
                *(CopyWord *)out = *(const CopyWord *)in;
                out += 8;
                in += 8;
                count -= 8;
            }
        }
    }

    while (count >= 8) {
        ((struct UnalignedWord *)out)->value = ((const struct UnalignedWord *)in)->value;
        out += 8;
        in += 8;
        count -= 8;
    }
    if (count & 4) {
        struct Word32 {
            unsigned int value;
        } __attribute__((packed));
        ((struct Word32 *)out)->value = ((const struct Word32 *)in)->value;
        out += 4;
        in += 4;
    }
    if (count & 2) {
        out[0] = in[0];
        out[1] = in[1];
        out += 2;
        in += 2;
    }
    if (count & 1)
        *out = *in;
}
