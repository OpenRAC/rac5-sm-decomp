struct Item;
struct GridConfig;
struct Owner;
struct Config;

extern void func_1052F8(struct Owner *owner, int slot, struct Config *config,
                        int start, int count, int wrap, int tag);

void func_105510(struct Item *object, int slot, struct GridConfig *config)
{
    func_1052F8((struct Owner *)object, slot, (struct Config *)config, 0, 0, 0, 0);
}
