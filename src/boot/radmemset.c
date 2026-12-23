/* RAC5 role
 * Symbol: radmemset
 * Name: radmemset
 * Kind: recovered
 * Subsystem: RAD library / Memory
 * Confidence: high
 * Behavior: Fills a memory area with one byte value. After the first bytes
 *   up to a 16-byte boundary it writes quadwords, 128 bytes per step for 512
 *   bytes or more, and then the rest.
 * Evidence: The boot symbol table names this address, and the Bink player
 *   clears its buffers with it.
 * Scope: SCUS_976.15, BOOT 0x01EB0148, one placement
 */

/* USA boot 0x01EB0148, 560 bytes. */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    unsigned int value;
} __attribute__((packed)) UnalignedWord;

typedef struct {
    unsigned long value;
} __attribute__((packed)) UnalignedLong;

/* A quadword from two 64-bit registers. */
static __inline__ u128 pcpyld_asm(unsigned long high, unsigned long low)
{
    u128 result;

    /* FAKEMATCH: one multimedia operation on 64-bit registers. The builtin function of the compiler takes quadwords and
     * copies the register first; retail has no copy. */
    __asm__("pcpyld %0, %1, %2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

/* Stores one quadword. */
static __inline__ void sq_asm(void *to, int offset, u128 value)
{
    /* FAKEMATCH: a plain store of a quadword. The compiler moves its own store into the delay slot of a branch; retail
     * keeps the store in front and has a nop there. */
    __asm__("sq %1, %0" : "=m"(*(u128 *)((char *)to + offset)) : "r"(value));
}

/* Stores the low word of a register at any address. */
static __inline__ void usw_asm(void *to, unsigned long value)
{
    /* FAKEMATCH: the unaligned store of a word. The compiler cuts the 64-bit value to 32 bits first; retail stores the
     * register as it is. */
    __asm__("swl %1, 3(%0)\n\tswr %1, 0(%0)" : : "r"(to), "r"(value) : "memory");
}

void radmemset(void *destination, int value, unsigned int count)
{
    unsigned char *dst = destination;
    unsigned int byte = value & 0xFF;
    unsigned long pattern;
    unsigned char *end;
    u128 quad;

    pattern = byte | (byte << 8);
    pattern |= pattern << 16;
    if (count < 15) {
        if (count & 4) {
            count -= 4;
            usw_asm(dst, pattern);
            dst += 4;
        }
        if (count & 8) {
            pattern |= pattern << 32;
            ((UnalignedLong *)dst)->value = pattern;
            dst += 8;
            count -= 8;
        }
        if (count == 0)
            return;
        if (count == 1) {
            dst[0] = byte;
        } else if (count != 2) {
            dst[0] = byte;
            dst[1] = byte;
            dst[2] = byte;
        } else {
            dst[0] = byte;
            dst[1] = byte;
        }
        return;
    }

    pattern |= pattern << 32;
    if ((unsigned int)dst & 15) {
        end = (unsigned char *)((unsigned int)dst & 3);
        if (end != 0) {
            end = (unsigned char *)(4 - (unsigned int)end);
            count -= (unsigned int)end;
            end = (unsigned int)end + dst;
            do {
                *dst++ = byte;
            } while (dst != end);
        }
        if ((unsigned int)dst & 4) {
            *(unsigned int *)dst = pattern;
            dst += 4;
            count -= 4;
        }
        if ((unsigned int)dst & 8) {
            *(unsigned long *)dst = pattern;
            dst += 8;
            count -= 8;
        }
    }

    quad = pcpyld_asm(pattern, pattern);
    if (count >= 512) {
        end = dst + (count & ~127u);
        count &= 127;
        do {
            sq_asm(dst, 0, quad);
            sq_asm(dst, 16, quad);
            sq_asm(dst, 32, quad);
            sq_asm(dst, 48, quad);
            sq_asm(dst, 64, quad);
            sq_asm(dst, 80, quad);
            sq_asm(dst, 96, quad);
            sq_asm(dst, 112, quad);
            dst += 128;
        } while (dst != end);
    }
    end = dst + (count & ~63u);
    count &= 63;
    while (dst != end) {
        sq_asm(dst, 0, quad);
        sq_asm(dst, 16, quad);
        sq_asm(dst, 32, quad);
        sq_asm(dst, 48, quad);
        dst += 64;
    }
    if (count & 32) {
        sq_asm(dst, 0, quad);
        sq_asm(dst, 16, quad);
        count -= 32;
        dst += 32;
    }
    if (count & 16) {
        sq_asm(dst, 0, quad);
        count -= 16;
        dst += 16;
    }
    if (count & 8) {
        *(unsigned long *)dst = pattern;
        dst += 8;
        count -= 8;
    }
    if (count & 4) {
        *(unsigned int *)dst = pattern;
        dst += 4;
        count -= 4;
    }
    if (count == 0)
        return;
    if (count == 1) {
        dst[0] = byte;
        return;
    }
    if (count != 2) {
        dst[2] = byte;
        *(unsigned short *)dst = pattern;
        return;
    }
    *(unsigned short *)dst = pattern;
}
