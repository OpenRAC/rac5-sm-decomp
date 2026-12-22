/* RAC5 role
 * Symbol: func_02C690
 * Name: SortHeapDown
 * Kind: descriptive
 * Subsystem: Core / Sorting
 * Confidence: high
 * Behavior: Runs the extraction pass of a heap sort on 16-bit values. While
 *   more than one element is left it stores the heap top in the last place,
 *   sifts the former last value down from index 0 in the shorter heap and
 *   moves the end one element back. Returns nothing.
 * Evidence: func_02C558 is the sift-down step and receives index 0, the
 *   shrinking element count and the displaced value. The caller
 *   LEVEL_01_036FF8 builds the heap first and calls this body last. What the
 *   16-bit values index is not established here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x02C690, LEVEL_21.REL + 0x02C690; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x02C690 */
extern "C" void func_02C558(unsigned short *heap, int hole, int count, unsigned short value);

template <class Iterator>
struct IteratorTraits;

template <class T>
struct IteratorTraits<T *> {
    typedef T Value;
    typedef int Distance;
};

template <class Iterator>
inline typename IteratorTraits<Iterator>::Value *ValueType(const Iterator &)
{
    return 0;
}

template <class Iterator>
inline typename IteratorTraits<Iterator>::Distance *DistanceType(const Iterator &)
{
    return 0;
}

template <class Iterator, class T, class Distance>
inline void PopHeapInto(Iterator first, Iterator last, Iterator result, T value, Distance *)
{
    *result = *first;
    func_02C558(first, Distance(0), Distance(last - first), value);
}

template <class Iterator, class T>
inline void PopHeapAux(Iterator first, Iterator last, T *)
{
    PopHeapInto(first, last - 1, last - 1, T(*(last - 1)), DistanceType(first));
}

template <class Iterator>
inline void PopHeap(Iterator first, Iterator last)
{
    PopHeapAux(first, last, ValueType(first));
}

extern "C" void func_02C690(unsigned short *heap, unsigned short *end)
{
    while (end - heap > 1) {
        PopHeap(heap, end--);
    }
}
