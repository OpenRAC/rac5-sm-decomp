/*
 * USA LEVEL_01.REL candidate [0x104CA8, 0x104D78).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 208 / 208 bytes.
 * First differing word at +0x4.
 * Recover the producer of the paired bounds and the other helper's full
 * mixed ABI, then compare the two pointer lifetimes and branch delay slots.
 */
struct Pair {
    float x;
    float y;
};

struct Distribution {
    float unused_prefix[2];
    float controls[4];
};

struct OffsetRange {
    float prefix;
    float low;
    float high;
};

struct OffsetDistribution {
    struct OffsetRange ranges[2];
    unsigned char rest[0x28];
};

extern void func_121FC8(float, float, float, float, struct Pair *, struct Pair *);
extern void func_121E68(float lo, float hi, float *out);

void func_104CA8(struct Pair *output, const struct Distribution *input,
                 int count)
{
    const struct OffsetDistribution *distribution;
    struct Pair *end;

    func_121FC8(input->controls[0], input->controls[1], input->controls[2],
                input->controls[3], output, output + 1);
    output += 2;
    end = output + count * 2;
    distribution = (const struct OffsetDistribution *)(input + 1);
    do {
        const struct OffsetRange *range = distribution->ranges;
        struct Pair *pair = output;
        const float *lo = &range->low;
        const float *hi = &range->high;
        unsigned int i;

        output += 2;
        ++distribution;
        for (i = 0; i < 2; ++i, ++pair) {
            func_121E68(*lo, *hi, &pair->x);
            lo = (const float *)((const unsigned char *)lo + sizeof(*range));
            hi = (const float *)((const unsigned char *)hi + sizeof(*range));
        }
    } while (output != end);
}
