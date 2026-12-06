/* Accept an actor when both original rejection predicates return zero. */
extern int func_037A10(char *object);
extern int func_037C08(char *object);

struct Obj;

int func_14F0C0(struct Obj *object, int selector)
{
    long long result = 0;

    if (func_037A10((char *)object) == 0)
        result = func_037C08((char *)object) == 0;
    return result;
}
