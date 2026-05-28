#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <queue>

namespace data_structures {

    template<typename Type>
    class BinarySearchTree {
    private:
        struct Vertex {
            Vertex* leftChild;
            Vertex* rightChild;
            Type key;

            explicit Vertex(Type value);
        };

        Vertex* treeRoot;
        size_t vertexCount;

        static void destroySubtree(Vertex* vertex);
        static Vertex* cloneSubtree(const Vertex* source);
        static void traversePreOrder(std::ostream& output, Vertex* vertex);
        static void traverseInOrder(std::ostream& output, Vertex* vertex);
        static void traversePostOrder(std::ostream& output, Vertex* vertex);
        static void serializeVertex(std::ofstream& file, Vertex* vertex);

        Vertex* deserializeVertex(std::ifstream& file);
        Vertex* findMinimum(Vertex* vertex) const;
        Vertex* removeVertex(Vertex* vertex, const Type& element);
        void displayTree(Vertex* vertex, std::ostream& output, int level) const;
        void updateVertexCount();

    public:
        BinarySearchTree();
        BinarySearchTree(const BinarySearchTree& other);
        BinarySearchTree(BinarySearchTree&& other) noexcept;
        ~BinarySearchTree();

        BinarySearchTree& operator=(const BinarySearchTree& other);
        BinarySearchTree& operator=(BinarySearchTree&& other) noexcept;

        bool add(const Type& element);
        bool search(const Type& element) const;
        bool remove(const Type& element);
        void clear();
        size_t size() const;
        bool empty() const;

        void preorderPrint(std::ostream& output = std::cout) const;
        void inorderPrint(std::ostream& output = std::cout) const;
        void postorderPrint(std::ostream& output = std::cout) const;

        void saveToFile(const std::string& filename) const;
        void loadFromFile(const std::string& filename);
        void printStructure(std::ostream& output = std::cout) const;

        friend std::ostream& operator<<(std::ostream& output, const BinarySearchTree& tree) {
            tree.inorderPrint(output);
            return output;
        }
    };

}

#include "source.cpp"