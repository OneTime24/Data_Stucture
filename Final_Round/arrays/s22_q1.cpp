// Take two unsorted arrays A and B of the same size n. 
// Return a new array containing their common elements, inserted in descending 
// order as each element is found (do not sort at the end). Pointers only.
// Example: A = [6, 5, 7, 1, 9], B = [4, 9, 3, 7, 1] → [9, 7, 1].   


int* sortedIntersect(int *A, int *B, int n, int &outSize) {
    int *res = new int[n];
    outSize = 0;

    for (int *pa = A; pa < A + n; pa++) {
        // Check if *pa exists in B
        bool inB = false;
        for (int *pb = B; pb < B + n; pb++) {
            if (*pa == *pb) {
                inB = true;
                break;
            }
        }
        if (!inB) continue;

        // Avoid duplicates already in res
        bool dup = false;
        for (int *pr = res; pr < res + outSize; pr++) {
            if (*pr == *pa) {
                dup = true;
                break;
            }
        }
        if (dup) continue;

        // Insert *pa into res keeping descending order (shift smaller elements right)
        int *pos = res + outSize;
        while (pos > res && *(pos - 1) < *pa) {
            *pos = *(pos - 1);
            pos--;
        }
        *pos = *pa;
        outSize++;
    }
    return res;
}