#include <iostream>

using namespace std;

struct Node {
	bool is_codeword;
	Node* left = nullptr;
	Node* right = nullptr;
};

bool Prefix(Node* root);
bool Full(Node* root);
//bool Separability(Node* root);
//bool Super_separability(Node* root);

int main() {
	return 0;
}