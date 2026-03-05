//
// Created by dperezj on 2/24/2026.
//

#ifndef MYBST_H
#define MYBST_H
#include <iostream>
#include <vector>
#include "MyBinaryTree.h"
using namespace std;
template<typename  Type>
class MyBST: public MyBinaryTree<Type> {
    Node* root;
    int nodes;

public:
    class Node {
        Type data;
        Node* left;
        Node* right;
        Node* parent;

        Node(): data(NULL), left(nullptr), right(nullptr), parent(nullptr) {}
        Node(Type& data): data(data), left(nullptr), right(nullptr), parent(nullptr) {}
    };
    MyBST(): root(nullptr), nodes(0) {};

    ~MyBST() override {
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

    Node& findSmallest(Node& start) {
        if (start.left == nullptr) {
            return start;
        }
        return findSmallest(*start.left);
    }

    Node& findLargest(Node& start) {
        if (start.right == nullptr) {
            return start;
        }
        return findSmallest(*start.left);
    }

    void insert(Type& value) override {
        nodes++;
        if (root==nullptr) {
            root = new Node(value);
            return;
        }
        Node* papa = root;
        while (true) {
            if (papa->data <= value) {
                if (papa->right==nullptr) {
                    Node* newest = new Node(value);

                    papa->right = newest;
                    newest->parent = papa;
                    return;
                }
                papa = papa->left;
            }else{
                if (papa->left==nullptr) {
                    Node* newest = new Node(value);
                    papa->left = newest;
                    newest->parent = papa;
                    return;
                }
                papa=papa->right;
            }
        }
    }

    bool contains(Type& value) override {
        if (root ==nullptr) return false;
        Node* papa = root;
        while (true) {
            if (papa->data == value) {
                return true;
            }
            if (papa->data >= value) {
                if (papa->left==nullptr)
                    return false;
                papa = papa->left;
            }else {
                if (papa->right==nullptr)
                    return false;
                papa = papa->right;
            }
        }
    }

    bool remove(Type& value) override {
        if (root == nullptr) return false;
        Node* papa = root;
        if (root->data == value) {
            if (root->right == nullptr) {
                Node* temp = root;
                root = root->left;
                if (root != nullptr)
                    root->parent = nullptr;
                delete temp;
                return true;
            }

            Node* smallest = findSmallest(papa->right);

            root->data = smallest->data;
            //make sure smallest has children taken care of
            Node* parent = smallest->parent;
            Node* replacement = smallest->right;

            if (parent->left == smallest)
                parent->left = replacement;
            else
                parent->right = replacement;

            if (replacement != nullptr)
                replacement->parent = parent;

            delete smallest;
            return true;
        }
        //find node with value
        while (papa != nullptr && papa->data != value) {
            if (papa->data > value) {
                papa = papa->left;
            }else {
                papa = papa->right;
            }
        }
        if (papa == nullptr) return false;
        //is a leaf
        if (papa->left == nullptr && papa->right == nullptr) {
            Node* parent = papa->parent;
            if (parent->left == papa) {
                parent->left = nullptr;
                delete papa;
                return true;
            }
            parent->right = nullptr;
            delete papa;
            return true;
        }
        //has one child (left)
        if (papa->right == nullptr) {
            Node* parent = papa->parent;
            Node* next = papa->left;
            if (parent->left == papa) {
                parent->left = next;
                next->parent = parent;
                delete papa;
                return true;
            }
            parent->right = next;
            next->parent = parent;
            delete papa;
            return true;
        }
        //has one child (right)
        if (papa->left == nullptr) {
            Node* parent = papa->parent;
            Node* next = papa->right;
            if (parent->left == papa) {
                parent->left = next;
                next->parent = parent;
                delete papa;
                return true;
            }
            parent->right = next;
            next->parent = parent;
            delete papa;
            return true;
        }
        //has two children
        Node* smallest = findSmallest(papa->right);
        papa->data = smallest->data;

        Node* parent2 = smallest->parent;
        Node* replacement = smallest->right;
        //take care of the kid before going crazy
        if (parent2->left == smallest)
            parent2->left = replacement;
        else
            parent2->right = replacement;
        if (replacement != nullptr)
            replacement->parent = parent2;
        delete smallest;
        return true;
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
    //prints the tree in reverse order
    void reverseInOrder(Node* current) override {
        if (current == nullptr)
            return;
        reverseInOrder(current->right);
        cout << current->data << " ";
        reverseInOrder(current->left);
    }
    void duplicateValue(Type& value) override {
        if (root == nullptr)
            throw std::logic_error("Tree is empty");
        Node* pointer = root;
        while (pointer != nullptr && pointer->data != value) {
            if (value < pointer->data) {
                pointer = pointer->left;
            } else {
                pointer = pointer->right;
            }
        }
        if (pointer == nullptr)
            throw std::logic_error("Element not found");
        Node* duplicate = new Node(pointer->data);
        // Attach duplicate as left child
        duplicate->parent = pointer;
        duplicate->left = pointer->left;
        if (pointer->left != nullptr) {
            pointer->left->parent = duplicate;
        }
        pointer->left = duplicate;
    }
    void swapNodes(Type& value1, Type& value2) override { //assumes it contains both
        if (value1==value2) return;
        throw std::logic_error("Swap not possible");
    }

    //DFS
    int height(Node* start) override {
        if (start == nullptr) return 0;
        const int hLeft = height(start->left);
        const int hRight = height(start->right);
        return 1+max(hLeft,hRight);
    }

    int countLeaves(Node* start) override {
        if (start == nullptr) return 0;
        if (start->left == nullptr && start->right == nullptr) return 1;
        return countLeaves(start->left) + countLeaves(start->right);
    }

    int countInternalNodes() override {
        return nodes-countLeaves(root);
    }
    vector<Type> pathToNode(Type& value) override {
        vector<Type> path;
        Node* pointer = root;
        while (pointer != nullptr) {
            path.push_back(pointer->data);
            if (pointer->data == value) {
                return path;
            }
            if (value < pointer->data) {
                pointer = pointer->left;
            } else {
                pointer = pointer->right;
            }
        }
        throw std::logic_error("value not found");
    }
};

#endif
