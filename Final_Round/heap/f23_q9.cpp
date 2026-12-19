// Q4. Construct a Tree-Based Min-Heap from an Array

Node* buildTreeFromHeap(int arr[], int i, int n) { // 1-indexed
    if (i > n) return nullptr;
    Node* root = new Node(arr[i]);
    root->left = buildTreeFromHeap(arr, 2 * i, n);
    root->right = buildTreeFromHeap(arr, 2 * i + 1, n);
    return root;
}



// Initial call: Node* root = buildTreeFromHeap(arr, 1, n);