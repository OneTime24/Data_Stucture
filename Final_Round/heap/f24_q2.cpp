
// Write a recursive function that tells whether 
// a binary tree of integers is a min-heap or not linkedlist implemented (zero marks for non-recursive):



int countNodes(Node* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

bool isComplete(Node* root, int index, int totalNodes) {
    if (!root) return true;
    if (index >= totalNodes) return false;
    return isComplete(root->left, 2 * index + 1, totalNodes) &&
           isComplete(root->right, 2 * index + 2, totalNodes);
}

bool hasMinOrder(Node* root) {
    if (!root) return true;
    if (root->left && root->data > root->left->data) return false;
    if (root->right && root->data > root->right->data) return false;
    return hasMinOrder(root->left) && hasMinOrder(root->right);
}

bool isMinHeapTree(Node* root) {
    int total = countNodes(root);
    return isComplete(root, 0, total) && hasMinOrder(root);
}