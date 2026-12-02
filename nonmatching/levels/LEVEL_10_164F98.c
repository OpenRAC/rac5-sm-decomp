/* USA EliteCloneMuscle class callback, 64 bytes, locally exact.
 * The accepted EliteCloneSpeedy placement has the same bytes and callee.
 * The helper reads and writes the bounds through its leading two pointers.
 * Reopen with the accepted callback and helper declarations reconciled.
 */
struct CheckParameters;
struct CheckContext;

struct Link {
    char pad0[0x30];
    int f30;
};

struct Rec {
    char pad0[0x40];
    struct Link *f40;
    char pad44[0x10];
    struct CheckParameters *parameters;
};

extern int func_031848(float *lower, float *upper, struct Rec *rec,
                       struct CheckParameters *parameters, struct CheckContext *context);

int func_164F98(float *lower, float *upper, struct Rec *rec)
{
    if (func_031848(lower, upper, rec, rec->parameters, 0) != 0)
        return rec->f40->f30;
    return 0;
}
