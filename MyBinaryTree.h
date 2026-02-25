//
// Created by dperezj on 2/24/2026.
//

#ifndef MYBINARYTREE_H
#define MYBINARYTREE_H
#include <vector>

template<typename Type>
class MyBinaryTree {
public:
    virtual ~MyBinaryTree() = default;

    virtual void insert(Type& value)=0;
    virtual bool contains(Type& value)=0;
    virtual bool remove(Type& value)=0;
    virtual int count(Type& value)=0;
    virtual Type findMin()=0;
    virtual Type findMax()=0;
    //prints the tree in reverse order
    virtual void reverseInOrder(Node* start)=0;
    virtual void duplicateValue(Type& value)=0;
    virtual void swapNodes(Type& value1, Type& value2)=0;
    virtual int height(Node* start)=0;
    virtual int countLeaves(Node* start)=0;
    virtual int countInternalNodes()=0;
    virtual std::vector<Type> pathToNode(Type& value)=0;
};
#endif
