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
bool Super_separability(Node* root);
Node* BuildTree(char* file);
bool Full(Node* root);
bool checkTreeFullness(Node* node);
void CollectWords(Node* node, string word, vector<string>& codewords);
void FreeTree(Node* root);

int main() {
	//Тесты: Последовательность - результаты тестов свойств
	//0 10 11 - 1 1 1 1
	//0 10 110 - 1 0 1 1
	//10 101 001 - 0 0 1 1
	//0 010 101 - 0 0 0 0
	//01 10 011 100 - 0 0 1 0
	cout << "Write path to your file: ";
	char file_in[256];
	cin >> file_in;
	system("cls");
	cout << "Your input file: " << file_in << endl;
	cout << "Write mode (1 - Prefix, 2 - Full, 3 - Separability, 4 - Super_separability, else - exit): ";
	int mode = 0;
	cin >> mode;
	switch (mode) {
		case 1: {
			Node* root = BuildTree(file_in);
			cout << Prefix(root);
			FreeTree(root);
			break; 
		}
		case 2: {
			Node* root = BuildTree(file_in);
			cout << Full(root);
			FreeTree(root);
			break;
		}
		case 3: {
			Node* root = BuildTree(file_in);
			cout << Separability(root);
			FreeTree(root);
			break;
		}
		case 4: {
			Node* root = BuildTree(file_in);
			cout << Super_separability(root);
			FreeTree(root);
			break;
		}
	default: exit(0);
	}
}

Node* BuildTree(char* file) {
	//Открываем файл
	fstream in;
	in.open(file);
	if (!in.is_open()) {
		cout << "Something went wrong..." << endl;
		return nullptr;
	}
	//Осуществляем проход по файлу и считываем двоичные последовательности
	//и строим дерево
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
	//Записываем последнюю двоичную последовательность в дерево
	if (ptr != root) {
		ptr->is_codeword = true;
	}
	in.close();
	return root;
}

bool Prefix(Node* root) {
	//Проверим корень
	if (!root) return true;
	//Если наткнулись на лист и у него есть потомки => возвращаем false
	if (root->is_codeword == true && (root->left != nullptr || root->right != nullptr)) return false;
	//Иначе осуществляем левый обход дерева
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
	//Если мы полностью обошли дерево, и не вышли по return false, т.е.
	//ни одно слово не ялвяется началом другого, тогда вернём true
	return true;
}

bool Full(Node* root) {
	//Проверка корня
	if (!root) return true;
	//Проверка префиксности, т.к. это одно из условий полноты кода
	if (!Prefix(root)) return false;
	//Проверка на полноту с помощью рекурсии
	return checkTreeFullness(root);
}

bool checkTreeFullness(Node* node) {
	if (!node) return true;
	//Если узел является словом => true
	if (node->is_codeword) return true;
	//Если у узла нет одного из потомков => false
	if (!node->left || !node->right) return false;
	//Продолжаем рекурсию для обоих потомков
	return checkTreeFullness(node->left) && checkTreeFullness(node->right);
}

void CollectWords(Node* node, string word, vector<string>& codewords) {
	//С помощью рекурсии и левого обхода дерева собираем все двоичные 
	//последовательности в вектор
	if (!node) return;
	if (node->is_codeword) codewords.push_back(word);
	CollectWords(node->left, word + "0", codewords);
	CollectWords(node->right, word + "1", codewords);
}

bool Separability(Node* root) {
	//Собираем все двоичные последовательности в вектор
	vector<string> codewords;
	CollectWords(root, "", codewords);
	//Строим множество по вектору, чтобы избежать повторов
	set<string> code_set(codewords.begin(), codewords.end());
	//Создаём множество остатка
	set<string> remainders = code_set;

	//Фиксируем размер самого длинного слова
	int max_len = 0;
	for (int i = 0; i < codewords.size(); i++) {
		if (codewords[i].size() > max_len) max_len = codewords[i].size();
	}
	//Осуществляем подсчёт верхней границы количества символов в векторе 
	int max_steps = static_cast<int>(max_len * codewords.size()) + 1;
	//Запускаем цикл
	for (int step = 0; step < max_steps && !remainders.empty(); step++) {
		//Создаём множество нового остатка
		set<string> next_remainders;
		//Проходимся по элементам текущего остатка
		for (set<string>::iterator it = remainders.begin(); it != remainders.end(); it++) {
			string rem = *it;
			//Проходимя по всем элементам вектора
			for (int i = 0; i < codewords.size(); i++) {
				string word = codewords[i];
				//Осуществляем проверку, на общие части в начале слов и в конце
				//и добавляем из в следующий остаток
				if (word.size() > rem.size() && word.compare(0, rem.size(), rem) == 0)
					next_remainders.insert(word.substr(rem.size()));
				if (rem.size() > word.size() && rem.compare(0, word.size(), word) == 0)
					next_remainders.insert(rem.substr(word.size()));
			}
		}
		//Обновляем остаток
		remainders = next_remainders;
		//Проходимся по остатоку, если пересечение с изначальным
		//множеством кодовых слов непустое => false
		for (set<string>::iterator it = remainders.begin(); it != remainders.end(); it++) {
			if (code_set.count(*it)) return false;
		}
	}
	//Если все множества остатков были пустыми множествами
	//в пересечении с изначальным множеством кодовых слов => true
	return true;
}

bool Super_separability(Node* root) {
	//Если код не разделимый, то он и не сильно разделимый => false
	if (!Separability(root)) return false;

	//Строим вектор двоичных слов
	vector<string> codewords;
	CollectWords(root, "", codewords);
	set<string> remainders(codewords.begin(), codewords.end());

	//Фиксируем размер самого длинного слова
	int max_len = 0;
	for (int i = 0; i < codewords.size(); i++) {
		if (codewords[i].size() > max_len) max_len = codewords[i].size();
	}
	//Осуществляем подсчёт верхней границы количества символов в векторе 
	int max_steps = static_cast<int>(max_len * codewords.size()) + 1;
	for (int step = 0; step < max_steps && !remainders.empty(); step++) {
		//Строим следующий остаток
		set<string> next_remainders;
		//Проходим по текущему остатку
		for (set<string>::iterator it = remainders.begin(); it != remainders.end(); it++) {
			string rem = *it;
			//Осуществляем проверку, на общие части в начале слов и в конце
			//и добавляем из в следующий остаток
			for (int i = 0; i < codewords.size(); i++) {
				string word = codewords[i];
				if (word.size() > rem.size() && word.compare(0, rem.size(), rem) == 0)
					next_remainders.insert(word.substr(rem.size()));
				if (rem.size() > word.size() && rem.compare(0, word.size(), word) == 0)
					next_remainders.insert(rem.substr(word.size()));
			}
		}
		//Обновляем остаток
		remainders = next_remainders;
	}
	//Возвращаем true, если пересечение множеств оказалось пустым, иначе => false
	return remainders.empty();
}

void FreeTree(Node* root) {
	if (root == nullptr) return;
	if (root->left != nullptr) {
		FreeTree(root->left);
	}
	if (root->right != nullptr) {
		FreeTree(root->right);
	}
	delete root;
}