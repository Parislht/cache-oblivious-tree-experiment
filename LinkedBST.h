#pragma once

#include <vector>
#include <algorithm>

// Estructura básica para los nodos del árbol
struct BinaryNode {
    int value;
    BinaryNode* leftChild;
    BinaryNode* rightChild;

    BinaryNode(int val) : value(val), leftChild(nullptr), rightChild(nullptr) {}
};

class LinkedBST {
private:
    BinaryNode* treeRoot;

    // Función recursiva para construir un árbol balanceado a partir de un arreglo ordenado
    BinaryNode* initializeFromSorted(const std::vector<int>& data, int start, int end) {
        if (start > end) return nullptr;

        int middle = start + (end - start) / 2;
        BinaryNode* newNode = new BinaryNode(data[middle]);

        newNode->leftChild = initializeFromSorted(data, start, middle - 1);
        newNode->rightChild = initializeFromSorted(data, middle + 1, end);

        return newNode;
    }

    // Libera la memoria de forma recursiva
    void deallocate(BinaryNode* node) {
        if (node == nullptr) return;

        deallocate(node->leftChild);
        deallocate(node->rightChild);

        delete node;
    }

public:
    // Constructor que prepara los datos y construye el árbol
    LinkedBST(std::vector<int> elements) {
        std::sort(elements.begin(), elements.end());
        elements.erase(std::unique(elements.begin(), elements.end()), elements.end());

        treeRoot = initializeFromSorted(elements, 0, (int)elements.size() - 1);
    }

    // Deshabilitar copias para evitar problemas de gestión de memoria
    LinkedBST(const LinkedBST&) = delete;
    LinkedBST& operator=(const LinkedBST&) = delete;

    // Busca un elemento de forma iterativa
    bool search(int target) const {
        BinaryNode* current = treeRoot;

        while (current != nullptr) {
            if (target == current->value) return true;

            if (target < current->value)
                current = current->leftChild;
            else
                current = current->rightChild;
        }

        return false;
    }

    ~LinkedBST() {
        deallocate(treeRoot);
    }
};