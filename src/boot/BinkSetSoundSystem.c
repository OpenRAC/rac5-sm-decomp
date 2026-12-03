/* Change the Bink sound system while registration is unlocked. A failed
 * factory call leaves the previously registered opener in place. */
typedef struct Bink Bink;
typedef struct BinkSound BinkSound;
typedef int (*BinkOpenSound)(BinkSound *, unsigned int, unsigned int, unsigned int,
                             unsigned int, Bink *);
typedef BinkOpenSound (*BinkSoundSystem)(int);

extern BinkSoundSystem D_01EFAF78;
extern BinkOpenSound D_01EFAF7C;
extern int D_01EFAF80;

int BinkSetSoundSystem(BinkSoundSystem factory, int driver)
{
    BinkOpenSound open;

    if (factory == 0) {
        return 0;
    }
    if (D_01EFAF78 == 0) {
        D_01EFAF78 = factory;
    }
    if (D_01EFAF78 != factory) {
        if (D_01EFAF80 != 0) {
            return 0;
        }
        D_01EFAF78 = factory;
    }
    open = D_01EFAF78(driver);
    if (open != 0) {
        D_01EFAF7C = open;
    }
    return D_01EFAF7C != 0;
}
