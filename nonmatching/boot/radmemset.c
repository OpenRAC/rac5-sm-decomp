/*
 * USA SCUS_976.15 boot radmemset at 0x01EB0148.
 * 560-byte retail body, measured with pinned -O2 -G0 and the pinned GNU
 * assembler.
 * Isolated SN link produced 556 bytes with 135 differing words, first at +0x4.
 * The aligned bulk path still materializes a repeated doubleword through a
 * union. Reopen with a compiler-supported duplicate-to-quadword form.
 */

typedef unsigned char Byte;
typedef unsigned long long DoubleWord;
typedef unsigned int QuadWord __attribute__((mode(TI), may_alias));

typedef struct __attribute__((packed, may_alias)) {
    unsigned int value;
} UnalignedWord;

typedef struct __attribute__((packed, may_alias)) {
    DoubleWord value;
} UnalignedDoubleWord;

typedef unsigned int Word __attribute__((may_alias));
typedef unsigned short HalfWord __attribute__((may_alias));
typedef DoubleWord AlignedDoubleWord __attribute__((may_alias));

typedef union {
    QuadWord value;
    DoubleWord halves[2];
} FillPattern;

void radmemset(void *destination, int value, unsigned int count)
{
    Byte *dst = destination;
    Byte *end;
    DoubleWord pattern;
    FillPattern fill;
    QuadWord quad;
    unsigned int unaligned;

    unsigned int word = (Byte)value;
    word |= word << 8;
    word |= word << 16;
    if (count < 15) {
        if (count & 4) {
            ((UnalignedWord *)dst)->value = word;
            dst += 4;
            count -= 4;
        }
        if (count & 8) {
            ((UnalignedDoubleWord *)dst)->value = word | ((DoubleWord)word << 32);
            dst += 8;
            count -= 8;
        }
        if (count != 0) {
            if (count == 3)
                dst[2] = (Byte)word;
            dst[0] = (Byte)word;
            if (count >= 2)
                dst[1] = (Byte)word;
        }
        return;
    }

    pattern = word | ((DoubleWord)word << 32);
    if ((unsigned int)dst & 15) {
        unaligned = (unsigned int)dst & 3;
        if (unaligned) {
            unaligned = 4 - unaligned;
            count -= unaligned;
            end = dst + unaligned;
            do {
                *dst++ = (Byte)pattern;
            } while (dst != end);
        }
        if ((unsigned int)dst & 4) {
            *(Word *)dst = (Word)pattern;
            dst += 4;
            count -= 4;
        }
        if ((unsigned int)dst & 8) {
            *(AlignedDoubleWord *)dst = pattern;
            dst += 8;
            count -= 8;
        }
    }

    fill.halves[0] = pattern;
    fill.halves[1] = pattern;
    quad = fill.value;
    if (count >= 512) {
        end = dst + (count & ~127u);
        count &= 127;
        do {
            ((QuadWord *)dst)[0] = quad;
            ((QuadWord *)dst)[1] = quad;
            ((QuadWord *)dst)[2] = quad;
            ((QuadWord *)dst)[3] = quad;
            ((QuadWord *)dst)[4] = quad;
            ((QuadWord *)dst)[5] = quad;
            ((QuadWord *)dst)[6] = quad;
            ((QuadWord *)dst)[7] = quad;
            dst += 128;
        } while (dst != end);
    }

    end = dst + (count & ~63u);
    count &= 63;
    while (dst != end) {
        ((QuadWord *)dst)[0] = quad;
        ((QuadWord *)dst)[1] = quad;
        ((QuadWord *)dst)[2] = quad;
        ((QuadWord *)dst)[3] = quad;
        dst += 64;
    }
    if (count & 32) {
        ((QuadWord *)dst)[0] = quad;
        ((QuadWord *)dst)[1] = quad;
        dst += 32;
    }
    if (count & 16) {
        *(QuadWord *)dst = quad;
        dst += 16;
    }
    if (count & 8) {
        *(AlignedDoubleWord *)dst = pattern;
        dst += 8;
    }
    if (count & 4) {
        *(Word *)dst = (Word)pattern;
        dst += 4;
    }
    if ((count & 3) == 1) {
        dst[0] = (Byte)pattern;
    } else if (count & 2) {
        if (count & 1)
            dst[2] = (Byte)pattern;
        *(HalfWord *)dst = (HalfWord)pattern;
    }
}
