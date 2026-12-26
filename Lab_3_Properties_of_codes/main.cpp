#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <set>

using namespace std;

struct Node {
	bool is_codeword = false;
	Node* left = nullptr;
	Node* right = nullptr;
};

bool Prefix(Node* root);
bool Full(Node* root);
bool Separability(Node* root);
//bool Super_separability(Node* root);
Node* BuildTree(char* file);
bool Full(Node* root);
bool checkTreeFullness(Node* node);
void CollectWords(Node* node, string word, vector<string>& codewords);

int main() {
	char file[] = "C:\\Users\\kolya\\Desktop\\test.txt";
	Node* root = BuildTree(file);
	cout << Full(root);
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
		if (c != '0' && c != '1' && c != ' ') {
			cout << "Provided wrong file!" << endl;
			return nullptr;
		}
		if (c == '0') {
			if (!ptr->left) ptr->left = new Node();
			ptr = ptr->left;
		}
		else if (c == '1') {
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

bool Full(Node* root) {
	if (!root) return true;
	if (!Prefix(root)) return false;
	return checkTreeFullness(root);
}

bool checkTreeFullness(Node* node) {
	if (!node) return true;
	if (node->is_codeword) return true;
	if (!node->left || !node->right) return false;
	return checkTreeFullness(node->left) && checkTreeFullness(node->right);
}

void CollectWords(Node* node, string word, vector<string>& codewords) {
	if (!node) return;
	if (node->is_codeword) codewords.push_back(word);
	CollectWords(node->left, word + "0", codewords);
	CollectWords(node->right, word + "1", codewords);
}

bool Separability(Node* root) {
	vector<string> codewords;
	CollectWords(root, "", codewords);
	set<string> code_set(codewords.begin(), codewords.end());
	set<string> remainders = code_set;

	int max_steps = static_cast<int>(codewords.size()) * 10 + 10;
	for (int step = 0; step < max_steps && !remainders.empty(); ++step) {
		set<string> next_remainders;
		for (set<string>::iterator it = remainders.begin(); it != remainders.end(); ++it) {
			string rem = *it;
			for (size_t i = 0; i < codewords.size(); ++i) {
				string word = codewords[i];
				if (word.size() > rem.size() && word.compare(0, rem.size(), rem) == 0)
					next_remainders.insert(word.substr(rem.size()));
				if (rem.size() > word.size() && rem.compare(0, word.size(), word) == 0)
					next_remainders.insert(rem.substr(word.size()));
			}
		}
		remainders = next_remainders;
		for (set<string>::iterator it = remainders.begin(); it != remainders.end(); ++it) {
			if (code_set.count(*it)) return false;
		}
	}
	return true;
}
}