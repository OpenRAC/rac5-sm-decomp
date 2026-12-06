/* The compiled span table advances in 12-byte records. */
struct LWListRecord {
    int selector;
    int start;
    int limit;
};
