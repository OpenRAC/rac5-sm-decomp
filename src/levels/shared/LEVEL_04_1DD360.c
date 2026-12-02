/* USA Metalis and Dayni Moon, 116 bytes each. The pinned link reproduces
 * Metalis. Dayni Moon first differs at +0x18 under the default resolver.
 * Reopen with reviewed placement bindings for the three accepted helpers.
 */
typedef struct Registration Registration;

struct Registration {
    Registration *next;
    unsigned char pad04[0x10];
    Registration **previous_next;
};

typedef struct {
    unsigned char pad00[0xCC];
    Registration registration;
    unsigned char padE4[0x20];
    char *sound;
} State;

struct A {
    char p0[0x58];
    char *f58;
};

extern void func_083F98(char *record);
extern void func_0333E0(char *object);
extern void func_0335D8(struct A *object);

void func_1DD360(void *record)
{
    struct A *obj = record;
    State *state = (State *)obj->f58;
    Registration *registration;

    func_083F98(state->sound);
    func_0333E0(record);
    func_0335D8(obj);
    registration = &state->registration;
    if (registration->previous_next != 0) {
        *registration->previous_next = registration->next;
        if (registration->next != 0)
            registration->next->previous_next = registration->previous_next;
        registration->previous_next = 0;
    }
}
