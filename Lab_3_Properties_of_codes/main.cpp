#include <iostream>
#include <fstream>

using namespace std;

struct Node {
	bool is_codeword = false;
	Node* left = nullptr;
	Node* right = nullptr;
};

bool Prefix(Node* root);
bool Full(Node* root);
//bool Separability(Node* root);
//bool Super_separability(Node* root);
Node* BuildTree(char* file);

int main() {
	char file[] = "C:\\Users\\kolya\\Desktop\\test.txt";
	Node* root = BuildTree(file);
	cout << Prefix(root);
	return 0;
}

Node* BuildTree(char* file) {
	fstream in;
	in.open(file);
	if (!in.is_open()) {
		cout << "Something went wrong..." << endl;
		return nullptr;
	}
	Node* root = new Node;
	Node *ptr = root;
	char c;
	while (in.get(c)) {
		if (c != 48 && c != 49 && c != 32) {
			cout << "Provided wrong file!" << endl;
			return nullptr;
		}
		if (c == 48) {
			if (!ptr->left) ptr->left = new Node();
			ptr = ptr->left;
		}
		else if (c == 49) {
			if (!ptr->right) ptr->right = new Node();
			ptr = ptr->right;
		}
		else {
			ptr->is_codeword = true;
			ptr = root;
		}
	}
	if (ptr != root) {
		ptr->is_codeword = true;
	}
	in.close();
	return root;
}

bool Prefix(Node* root) {
	if (!root) return true;

	if (root->is_codeword == true && (root->left != nullptr || root->right != nullptr)) return false;
	if (root->left) {
		if (!Prefix(root->left)) {
			return false; 
		}
	}
	if (root->right) {
		if (!Prefix(root->right)) {
			 return false;
		}
	}
	return true;
}