struct tagFUNC;
void WrnVirtualConstantFoldCompareMarkArcs(tagFUNC *func, int done);
void WrnVirtualConstantFoldComparePropagateVisited(tagFUNC *func);

// Marks the arcs, spreads the marks, then goes over the arcs a second time.
// @ 0x10101080 exact
void WrnVirtualConstantFoldCompare(tagFUNC *func)
{
    WrnVirtualConstantFoldCompareMarkArcs(func, 0);
    WrnVirtualConstantFoldComparePropagateVisited(func);
    WrnVirtualConstantFoldCompareMarkArcs(func, 1);
}
