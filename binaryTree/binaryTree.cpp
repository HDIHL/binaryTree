#include <iostream>
#include <string>
#include <vector>


using namespace std;


struct Violation {
    string date;
    string type;
};


struct Node {                     //узел дерева
    string carNumber;            
    vector<Violation> violations; //список нарушений
    Node* left;
    Node* right;

    Node(const string& number, const Violation& v) {
        carNumber = number;
        violations.push_back(v);
        left = right = nullptr;
    }
};


Node* insert(Node* root, const string& number, const Violation& v) {      //вставка записи
    if (root == nullptr) {
        return new Node(number, v);
    }
    if (number < root->carNumber) {
        root->left = insert(root->left, number, v);
    }
    else if (number > root->carNumber) {
        root->right = insert(root->right, number, v);
    }
    else {
        root->violations.push_back(v);
    }
    return root;
}


void printAll(Node* root) {              //печать всех записей
    if (root == nullptr) return;
    printAll(root->left);
    cout << "Car number: " << root->carNumber << endl;
    for (const auto& v : root->violations) {
        cout << "  Date: " << v.date << ", Type: " << v.type << endl;
    }
    printAll(root->right);
}


void printByNumber(Node* root, const string& number) {       //печать по номеру
    if (root == nullptr) {
        cout << "No records found for " << number << endl;
        return;
    }
    if (number < root->carNumber) {
        printByNumber(root->left, number);
    }
    else if (number > root->carNumber) {
        printByNumber(root->right, number);
    }
    else {
        cout << "Car number: " << root->carNumber << endl;
        for (const auto& v : root->violations) {
            cout << "  Date: " << v.date << ", Type: " << v.type << endl;
        }
    }
}


void printByRange(Node* root, const string& start, const string& end) {  //печать по диапазону номеров
    if (root == nullptr) return;
    if (root->carNumber > start) printByRange(root->left, start, end);
    if (root->carNumber >= start && root->carNumber <= end) {
        cout << "Car number: " << root->carNumber << endl;
        for (const auto& v : root->violations) {
            cout << "  Date: " << v.date << ", Type: " << v.type << endl;
        }
    }
    if (root->carNumber < end) printByRange(root->right, start, end);
}

void menu() {

    Node* root = nullptr;
    int choice;
    do {
        cout << "\nmenu:\n";
        cout << "1. add violation\n";
        cout << "2. print all\n";
        cout << "3. print by number\n";
        cout << "4. print by range\n";
        cout << "0. exit\n";
        cout << "enter choice: ";
        cin >> choice;

        cin.ignore(); 

        if (choice == 1) {
            string number, date, type;
            cout << "enter car number: ";
            getline(cin, number);
            cout << "enter date: ";
            getline(cin, date);
            cout << "enter type of violation: ";
            getline(cin, type);
            Violation v{ date, type };
            root = insert(root, number, v);
        }
        else if (choice == 2) {
            printAll(root);
        }
        else if (choice == 3) {
            string number;
            cout << "enter car number: ";
            getline(cin, number);
            printByNumber(root, number);
        }
        else if (choice == 4) {
            string start, end;
            cout << "enter start number: ";
            getline(cin, start);
            cout << "enter end number: ";
            getline(cin, end);
            printByRange(root, start, end);
        }
        else if (choice != 0) {
            cout << "error\n";
        }
    } while (choice != 0);

    //память освободится автоматически при завершении программы
    cout << endl;
}

int main() {

    menu();
    return 0;
}

