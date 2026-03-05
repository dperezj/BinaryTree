//
// Created by dperezj on 3/4/2026.
//

#ifndef MYAVL_H
#define MYAVL_H
#include <iostream>
#include <algorithm>
#include "MyBinaryTree.h"
using namespace std;
template<typename  Type>
class MyAVL: public MyBinaryTree<Type> {
    Node* root{};
    int nodes;

public:
    class Node {
    public:
        Type data;
        Node* left;        Node* right;
        int height;


        Node(): data(Type()), left(nullptr), right(nullptr), height(0) {}
        Node(const Type& data): data(data), left(nullptr), right(nullptr), height(0) {}
    };
    MyAVL(): root(nullptr){}


    ~MyAVL() override {
        clear(root);
        root = nullptr;
    }
    void clear(Node* current) {
        if (current == nullptr) {
            return;
        }
        clear(current->left);
        clear(current->right);
        delete current;
    }

    Node* findSmallest(Node* start) {
        if (start->left == nullptr) {
            return start;
        }
        return findSmallest(start->left);
    }


    int height(Node* start) override {
        if (start == nullptr)
            return -1;
        return start->height;
    }

    int balanceFactor(Node* node) {
        return height(node->left) - height(node->right);
    }

    Node* rotateRight(Node* node) {
        if (node == nullptr || node->left == nullptr)
            return node;
        Node* C = node->left;
        node->left = C->right;
        C->right = node;
        // update heights
        node->height = 1 + max(height(node->left), height(node->right));
        C->height = 1 + max(height(C->left), height(C->right));
        return C; // to be attached to parent
    }
    Node* rotateLeft(Node* node) {
        if (node == nullptr || node->right == nullptr)
            return node;
        Node* C = node->right;
        node->right = C->left;
        C->left = node;

        node->height = 1 + max(height(node->left), height(node->right));
        C->height = 1 + max(height(C->left), height(C->right));

        return C; // to be attached to parent
    }

    void insert(Type& value) override {
        root = insert(root, value);
    }



    Node* insert(Node* current, Type& value) {
        if (current == nullptr) {
            nodes++;
            return new Node(value);
        }

        if (value < current->data) {
            current->left = insert(current->left, value);
            nodes++;
        }
        else if (value > current->data) {
            current->right = insert(current->right, value);
            nodes++;
        }
        else return current; //  no duplicates

        //  update height
        current->height = 1 + max(height(current->left), height(current->right));
        int balance = balanceFactor(current);

        // LL
        if (balance > 1 && value < current->left->data)
            return rotateRight(current);

        // RR
        if (balance < -1 && value > current->right->data)
            return rotateLeft(current);

        // LR
        if (balance > 1 && value > current->left->data) {
            current->left = rotateLeft(current->left);
            return rotateRight(current);
        }
        // RL
        if (balance < -1 && value < current->right->data){
            current->right = rotateRight(current->right);
            return rotateLeft(current);
        }

        return current;
    }

    bool contains(Type& value) override {
        Node* cur = root;

        while(cur != nullptr){
            if(value == cur->data)
                return true;

            if(value < cur->data)
                cur = cur->left;
            else
                cur = cur->right;
        }

        return false;
    }

    void remove(Type& value) override {
        root = remove(root, value);
    }

    Node* remove(Node* node, Type& value) {
        if (node==nullptr)
            return nullptr;

        // 1. Standard BST delete
        if (value < node->data) {
            node->left = remove(node->left, value);
        }
        else if (value > node->data) {
            node->right = remove(node->right, value);
        }else {
            nodes--;
            // node found

            //no children
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            }

            // one child
            if (node->left == nullptr){
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // two children
            Node* successor = findSmallest(node->right);
            node->data = successor->data;
            node->right = remove(node->right, successor->data);
        }

        if(node == nullptr)
            return node;

        // update height
        node->height = 1 + max(height(node->left), height(node->right));
        int balance = balanceFactor(node);

        // LL
        if (balance > 1 && balanceFactor(node->left) >= 0)
            return rotateRight(node);

        // LR
        if (balance > 1 && balanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // RR
        if (balance < -1 && balanceFactor(node->right) <= 0)
            return rotateLeft(node);

        // RL
        if (balance < -1 && balanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }
    int count(Type& value) override { //counts instances of the value

        int count = 0;
        Node* pointer = root;
        while (pointer != nullptr) {
            if (pointer->data == value) {
                count++;
                pointer = pointer->left; // duplicates go left
            } else if (value < pointer->data) {
                pointer = pointer->left;
            } else {
                pointer = pointer->right;
            }
        }
        return count;
    }

    Type findMin() override {
        if (root == nullptr) {
            throw std::logic_error("Tree is empty");
        }
        Node* pointer = root;
        while (pointer->left != nullptr) {
            pointer = pointer->left;
        }
        return pointer->data;
    }
    Type findMax() override {
        if (root == nullptr) {
            throw std::logic_error("Tree is empty");
        }
        Node* pointer = root;
        while (pointer->right != nullptr) {
            pointer = pointer->right;
        }
        return pointer->data;
    }
    int countLeaves(Node* start){
        if (start == nullptr) return 0;
        if (start->left == nullptr && start->right == nullptr) return 1;
        return countLeaves(start->left) + countLeaves(start->right);
    }
    int countInternalNodes(Node* start){
        return nodes - countLeaves(start);
    }
    void doubleAllValues(Node* current){
        if (current == nullptr)
            return;
        doubleAllValues(current->right);
        current->data = current->data * 2;
        doubleAllValues(current->left);
    }
    int sumLeaves(Node* start){
        if (start == nullptr) return 0;
        if (start->left == nullptr && start->right == nullptr) return start->data;
        return sumLeaves(start->left) + sumLeaves(start->right);
    }

    bool isLeaf(const Type& value) {
        Node* cur = root;
        while(cur != nullptr) {
            if(value == cur->data){
                return cur->left == nullptr && cur->right == nullptr;
            }
            if(value < cur->data)
                cur = cur->left;
            else
                cur = cur->right;
        }
        throw std::logic_error("not found");
    }
    int countNodesWithOneChild() {
        return countNodesWithOneChild(root);
    }
    int countNodesWithOneChild(Node* start) {
        if (start == nullptr)
            return 0;

        // Node has exactly one child
        bool hasOneChild = (start->left == nullptr) != (start->right == nullptr); // XOR
        int count = hasOneChild ? 1 : 0;

        return count + countNodesWithOneChild(start->left) + countNodesWithOneChild(start->right);

    }
    int countNodesWithTwoChildren(){
        return countNodesWithTwoChildren(root);
    }

    int countNodesWithTwoChildren(Node* start) {
        if (start == nullptr)
            return 0;

        bool hasTwoChildren = (start->left != nullptr && start->right != nullptr);
        int count = hasTwoChildren ? 1 : 0;

        return count + countNodesWithTwoChildren(start->left) + countNodesWithTwoChildren(start->right);
    }
};
#endif
