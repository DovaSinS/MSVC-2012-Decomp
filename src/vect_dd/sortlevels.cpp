class DataDependence {
    static void DD_SortLoopLevels(int count, char *const levels);
};

// Sorts loop levels by insertion, the smallest first.
// @ 0x100e90c0 layout
void DataDependence::DD_SortLoopLevels(int count, char *const levels)
{
    for (int i = 1; i < count; i++) {
        char level = levels[i];
        int j = i - 1;
        bool done = false;
        do {
            if (levels[j] > level) {
                levels[j + 1] = levels[j];
                j--;
                if (j < 0)
                    done = true;
            } else {
                done = true;
            }
        } while (!done);
        levels[j + 1] = level;
    }
}
