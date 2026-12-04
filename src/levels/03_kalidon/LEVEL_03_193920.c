/* Select a record in one of two four-slot banks. */
typedef struct Record Record;

typedef struct {
    char unknown[0x6C];
    Record *primary[4];
    Record *alternate[4];
} RecordBanks;

typedef struct {
    char unknown[0x54];
    RecordBanks *banks;
} Owner;

Record *func_193920(const Owner *owner, int use_alternate, unsigned int slot)
{
    const RecordBanks *banks = owner->banks;

    if (use_alternate == 0) {
        return banks->primary[slot];
    }
    return banks->alternate[slot];
}
