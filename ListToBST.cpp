
#include <iostream>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
};

struct TreeNode
{
    int val;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* treeify(ListNode*& curr, int i, int j)
{
    if (i > j)
        return nullptr;

    int mid = i + (j - i) / 2;

    TreeNode* node = new TreeNode();

    // Construct left subtree
    node->left = treeify(curr, i, mid - 1);

    // Assign current linked list value
    node->val = curr->val;
    curr = curr->next;

    // Construct right subtree
    node->right = treeify(curr, mid + 1, j);

    return node;
}

TreeNode* sortedListToBST(ListNode* head)
{
    int count = 0;

    ListNode* curr = head;

    // Count linked list nodes
    while (curr)
    {
        count++;
        curr = curr->next;
    }

    curr = head;

    return treeify(curr, 1, count);
}

// Print BST using inorder traversal
void inorder(TreeNode* root)
{
    if (!root)
        return;

    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
}

// Print BST structure (preorder)
void preorder(TreeNode* root)
{
    if (!root)
        return;

    cout << root->val << " ";
    preorder(root->left);
    preorder(root->right);
}

int main()
{
    // Create sorted linked list
    ListNode* head = new ListNode{1, nullptr};

    head->next = new ListNode{2, nullptr};
    head->next->next = new ListNode{3, nullptr};
    head->next->next->next = new ListNode{4, nullptr};
    head->next->next->next->next = new ListNode{5, nullptr};
    head->next->next->next->next->next = new ListNode{6, nullptr};
    head->next->next->next->next->next->next =
        new ListNode{7, nullptr};

    // Convert sorted linked list to BST
    TreeNode* root = sortedListToBST(head);

    cout << "Inorder Traversal: ";
    inorder(root);

    cout << "\nPreorder Traversal: ";
    preorder(root);

    cout << endl;

    return 0;
}
