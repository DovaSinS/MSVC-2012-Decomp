inline unsigned SetDirection(unsigned vector, int shift, unsigned direction)
{
    return (vector & ~(3 << shift)) | (direction << shift);
}
class DataDependence {
    static unsigned DD_ReverseDirectionVector(unsigned vector);
};

// Swaps < and > in every level of a direction vector. Two bits per level, the number of levels in bits 28 to 30.
// @ 0x100eeef0 forced 0,1,2,3,4,6,7,8,5
unsigned DataDependence::DD_ReverseDirectionVector(unsigned vector)
{
    int levels = (vector >> 28) & 7;
    for (int i = 1; i <= levels; i++)
        switch ((vector >> i * 2) & 3) {
        case 1:
            vector = SetDirection(vector, i * 2, 2);
            break;
        case 2:
            vector = SetDirection(vector, i * 2, 1);
            break;
        }
    return vector;
}
