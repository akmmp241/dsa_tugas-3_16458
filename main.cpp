/*
 * Akmal Muhammad Pridianto - A11.2025.16458
 * Kelas: A11.4210
 * Tugas 3
 * Note: sesuai deskripsi tugas yang ada di kulino saya akan menerapkan kreasi saya sendiri
 */
#include <iostream>

using namespace std;

class Node {
public:
    int data;
    Node *next;

    Node() {
        data = 0;
        next = nullptr;
    }

    Node(int data) {
        this->data = data;
        next = nullptr;
    }
};

class LinkedList {
public:
    Node *head;
    Node *tail;

    LinkedList() {
        head = nullptr;
        tail = nullptr;
    }

    void insertDepan(int value);

    void insertBelakang(int value);

    void insertMid(int value, int jml_node);

    void insertAfter(int key, int value);

    void insertBefore(int key, int value);

    void hapusMid(int jml_node);

    int hitungNode();

    void cetak();
};

int main() {
    LinkedList sll;
    sll.insertDepan(15);
    sll.insertDepan(30); // 30, 15
    sll.insertBelakang(24); // 30, 15, 24
    sll.insertDepan(87); // 87, 30, 15, 24

    sll.cetak();

    cout << "insertMid(18, 4)" << endl;
    sll.insertMid(18, sll.hitungNode()); // 87, 30, 18, 15, 24

    sll.cetak();

    cout << "insertMid(45, 5)" << endl;
    sll.insertMid(45, sll.hitungNode()); // 87, 30, 18, 45, 15, 24

    sll.cetak();

    cout << "hapusMid(6)" << endl;
    sll.hapusMid(sll.hitungNode()); // 87, 30, 18, 15, 24

    sll.cetak();

    cout << "hapusMid(5)" << endl;
    sll.hapusMid(sll.hitungNode()); // 87, 30, 15, 24

    sll.cetak();

    cout << "insertAfter(15, 4)" << endl;
    sll.insertAfter(15, 4); // 87, 30, 15, 4, 24

    cout << "insertAfter(24, 65)" << endl;
    sll.insertAfter(24, 65); // 87, 30, 15,4,24,65

    sll.cetak();

    cout << "insertBefore(30, 2)" << endl; // 87, 2, 30, 15, 4, 24, 65
    sll.insertBefore(30, 2);

    cout << "insertBefore(87, 44)" << endl; // 44, 2, 30, 15, 4, 24, 65`
    sll.insertBefore(87, 44);

    sll.cetak();

    return 0;
}

void LinkedList::insertDepan(int value) {
    Node *temp = new Node(value);

    //pakai konsep Negative-first Programming
    // menurut saya pribadi lebih mudah dibaca
    if (head == nullptr) {
        head = temp;
        tail = temp;
        return;
    }

    temp->next = head;
    head = temp;
}

void LinkedList::insertBelakang(int value) {
    Node *temp = new Node(value);

    if (head == nullptr) {
        head = temp;
        tail = temp;
        return;
    }

    tail->next = temp;
    tail = temp;
}

void LinkedList::insertMid(int value, int n) {
    int mid = (n + 1) / 2;

    Node *temp = head, *n_baru = new Node(value);

    for (int i = 1; i < mid; i++) {
        temp = temp->next;
    }

    n_baru->next = temp->next;
    temp->next = n_baru;
}

void LinkedList::insertAfter(int key, int value) {
    Node *temp = new Node(value);
    Node *current = head;

    while (current != nullptr && current->data != key) {
        current = current->next;
    }

    if (current == nullptr) return;

    temp->next = current->next;
    current->next = temp;

    if (temp->next == nullptr) tail = temp;
}

void LinkedList::insertBefore(int k, int value) {
    Node *temp = new Node(value);
    Node *current = head;
    Node *previous = head;

    while (current != nullptr && current->data != k) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) return;

    if (current == head) {
        temp->next = current;
        head = temp;
        return;
    }

    previous->next = temp;
    temp->next = current;
}

void LinkedList::hapusMid(int n) {
    int mid = (n + 1) / 2;

    // agar jika genap yang diapus elemen setelah tengah
    if (n % 2 != 0) mid -= 1;

    Node *temp = head, *current;

    for (int i = 1; i < mid; i++) {
        temp = temp->next;
    }
    current = temp->next;

    temp->next = current->next;
    current->next = nullptr;

    delete current;
}

int LinkedList::hitungNode() {
    Node *temp = head;
    int counter = 0;

    while (temp != nullptr) {
        counter++;
        temp = temp->next;
    }

    return counter;
}

void LinkedList::cetak() {
    Node *temp = head;

    while (temp != nullptr) {
        cout << "[ " << temp->data << " | " << temp->next << " ]";

        temp = temp->next;

        if (temp != nullptr) {
            cout << " ---> ";
        }
    }
    cout << endl << "head: " << head << endl;
    cout << "tail: " << tail << endl;

    cout << endl;
}
