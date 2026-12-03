/* Record the IOP opening handle and return the sound entry. */
extern int rac5_bink_open_handle;          /* 0x01FD4160 */
typedef struct Bink Bink;
typedef struct BinkSound BinkSound;
typedef int (*BinkOpenSound)(BinkSound *, unsigned int, unsigned int, unsigned int,
                             unsigned int, Bink *);
extern int rac5_bink_iop_entry(BinkSound *, unsigned int, unsigned int,
                               unsigned int, unsigned int, Bink *);

BinkOpenSound BinkOpenRAD_IOP(int handle) {
    rac5_bink_open_handle = handle;
    return rac5_bink_iop_entry;
}
