


bool isComplete(node* root, int i, int count) {
    if (root == nullptr)
        return true;

    if (i >= count)
        return false;

    return isComplete(root->left, 2*i + 1, count) &&
           isComplete(root->right, 2*i + 2, count);
}