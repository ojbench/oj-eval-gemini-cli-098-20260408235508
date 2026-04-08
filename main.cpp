#include <iostream>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

void insert(TreeNode*& root, int val) {
    if (!root) {
        root = new TreeNode(val);
        return;
    }
    if (val < root->val) {
        insert(root->left, val);
    } else {
        insert(root->right, val);
    }
}

void reverseInorder(TreeNode* root, int& cnt, int& ans) {
    if (!root || cnt <= 0) return;
    reverseInorder(root->right, cnt, ans);
    cnt--;
    if (cnt == 0) {
        ans = root->val;
        return;
    }
    reverseInorder(root->left, cnt, ans);
}

void deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    vector<int> nums;
    int val;
    while (cin >> val) {
        nums.push_back(val);
    }
    
    if (nums.empty()) return 0;
    
    int cnt = nums.back();
    nums.pop_back();
    
    TreeNode* root = nullptr;
    for (int num : nums) {
        insert(root, num);
    }
    
    int ans = -1;
    reverseInorder(root, cnt, ans);
    cout << ans << endl;
    
    deleteTree(root);
    
    return 0;
}
