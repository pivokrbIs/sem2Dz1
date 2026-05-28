#include "header.hpp"

namespace data_structures {

    template<typename Type>
    BinarySearchTree<Type>::Vertex::Vertex(Type value) : key(value), leftChild(nullptr), rightChild(nullptr) {}

    template<typename Type>
    void BinarySearchTree<Type>::destroySubtree(Vertex* vertex) {
        if (!vertex) return;
        destroySubtree(vertex->leftChild);
        destroySubtree(vertex->rightChild);
        delete vertex;
    }

    template<typename Type>
    typename BinarySearchTree<Type>::Vertex* BinarySearchTree<Type>::cloneSubtree(const Vertex* source) {
        if (!source) return nullptr;
        Vertex* newVertex = new Vertex(source->key);
        newVertex->leftChild = cloneSubtree(source->leftChild);
        newVertex->rightChild = cloneSubtree(source->rightChild);
        return newVertex;
    }

    template<typename Type>
    void BinarySearchTree<Type>::traversePreOrder(std::ostream& output, Vertex* vertex) {
        if (!vertex) return;
        output << vertex->key << " ";
        traversePreOrder(output, vertex->leftChild);
        traversePreOrder(output, vertex->rightChild);
    }

    template<typename Type>
    void BinarySearchTree<Type>::traverseInOrder(std::ostream& output, Vertex* vertex) {
        if (!vertex) return;
        traverseInOrder(output, vertex->leftChild);
        output << vertex->key << " ";
        traverseInOrder(output, vertex->rightChild);
    }

    template<typename Type>
    void BinarySearchTree<Type>::traversePostOrder(std::ostream& output, Vertex* vertex) {
        if (!vertex) return;
        traversePostOrder(output, vertex->leftChild);
        traversePostOrder(output, vertex->rightChild);
        output << vertex->key << " ";
    }

    template<typename Type>
    void BinarySearchTree<Type>::serializeVertex(std::ofstream& file, Vertex* vertex) {
        if (!vertex) {
            file << "null\n";
            return;
        }
        file << vertex->key << "\n";
        serializeVertex(file, vertex->leftChild);
        serializeVertex(file, vertex->rightChild);
    }

    template<typename Type>
    typename BinarySearchTree<Type>::Vertex* BinarySearchTree<Type>::deserializeVertex(std::ifstream& file) {
        std::string token;
        file >> token;
        if (token == "null") return nullptr;

        Type value;
        std::istringstream converter(token);
        converter >> value;

        Vertex* newVertex = new Vertex(value);
        newVertex->leftChild = deserializeVertex(file);
        newVertex->rightChild = deserializeVertex(file);
        return newVertex;
    }

    template<typename Type>
    typename BinarySearchTree<Type>::Vertex* BinarySearchTree<Type>::findMinimum(Vertex* vertex) const {
        while (vertex && vertex->leftChild) {
            vertex = vertex->leftChild;
        }
        return vertex;
    }

    template<typename Type>
    typename BinarySearchTree<Type>::Vertex* BinarySearchTree<Type>::removeVertex(Vertex* vertex, const Type& element) {
        if (!vertex) return nullptr;

        if (element < vertex->key) {
            vertex->leftChild = removeVertex(vertex->leftChild, element);
        }
        else if (element > vertex->key) {
            vertex->rightChild = removeVertex(vertex->rightChild, element);
        }
        else {
            if (!vertex->leftChild) {
                Vertex* temp = vertex->rightChild;
                delete vertex;
                vertexCount--;
                return temp;
            }
            else if (!vertex->rightChild) {
                Vertex* temp = vertex->leftChild;
                delete vertex;
                vertexCount--;
                return temp;
            }

            Vertex* minNode = findMinimum(vertex->rightChild);
            vertex->key = minNode->key;
            vertex->rightChild = removeVertex(vertex->rightChild, minNode->key);
        }
        return vertex;
    }

    template<typename Type>
    void BinarySearchTree<Type>::displayTree(Vertex* vertex, std::ostream& output, int level) const {
        if (!vertex) return;

        displayTree(vertex->rightChild, output, level + 1);
        for (int i = 0; i < level; i++) {
            output << "    ";
        }
        output << vertex->key << std::endl;
        displayTree(vertex->leftChild, output, level + 1);
    }

    template<typename Type>
    void BinarySearchTree<Type>::updateVertexCount() {
        vertexCount = 0;
        if (!treeRoot) return;

        std::queue<Vertex*> queue;
        queue.push(treeRoot);

        while (!queue.empty()) {
            Vertex* current = queue.front();
            queue.pop();
            vertexCount++;

            if (current->leftChild) queue.push(current->leftChild);
            if (current->rightChild) queue.push(current->rightChild);
        }
    }

    template<typename Type>
    BinarySearchTree<Type>::BinarySearchTree() : treeRoot(nullptr), vertexCount(0) {}

    template<typename Type>
    BinarySearchTree<Type>::BinarySearchTree(const BinarySearchTree& other)
            : treeRoot(cloneSubtree(other.treeRoot)), vertexCount(other.vertexCount) {}

    template<typename Type>
    BinarySearchTree<Type>::BinarySearchTree(BinarySearchTree&& other) noexcept
            : treeRoot(other.treeRoot), vertexCount(other.vertexCount) {
        other.treeRoot = nullptr;
        other.vertexCount = 0;
    }

    template<typename Type>
    BinarySearchTree<Type>::~BinarySearchTree() {
        destroySubtree(treeRoot);
    }

    template<typename Type>
    BinarySearchTree<Type>& BinarySearchTree<Type>::operator=(const BinarySearchTree& other) {
        if (this != &other) {
            destroySubtree(treeRoot);
            treeRoot = cloneSubtree(other.treeRoot);
            vertexCount = other.vertexCount;
        }
        return *this;
    }

    template<typename Type>
    BinarySearchTree<Type>& BinarySearchTree<Type>::operator=(BinarySearchTree&& other) noexcept {
        if (this != &other) {
            destroySubtree(treeRoot);
            treeRoot = other.treeRoot;
            vertexCount = other.vertexCount;
            other.treeRoot = nullptr;
            other.vertexCount = 0;
        }
        return *this;
    }

    template<typename Type>
    bool BinarySearchTree<Type>::add(const Type& element) {
        Vertex* newVertex = new Vertex(element);

        if (!treeRoot) {
            treeRoot = newVertex;
            vertexCount++;
            return true;
        }

        Vertex* current = treeRoot;
        Vertex* parent = nullptr;

        while (current) {
            parent = current;
            if (element < current->key) {
                current = current->leftChild;
            }
            else if (element > current->key) {
                current = current->rightChild;
            }
            else {
                delete newVertex;
                return false;
            }
        }

        if (element < parent->key) {
            parent->leftChild = newVertex;
        }
        else {
            parent->rightChild = newVertex;
        }

        vertexCount++;
        return true;
    }

    template<typename Type>
    bool BinarySearchTree<Type>::search(const Type& element) const {
        Vertex* current = treeRoot;

        while (current) {
            if (current->key == element) {
                return true;
            }
            if (element < current->key) {
                current = current->leftChild;
            }
            else {
                current = current->rightChild;
            }
        }
        return false;
    }

    template<typename Type>
    bool BinarySearchTree<Type>::remove(const Type& element) {
        if (!search(element)) return false;
        treeRoot = removeVertex(treeRoot, element);
        return true;
    }

    template<typename Type>
    void BinarySearchTree<Type>::clear() {
        destroySubtree(treeRoot);
        treeRoot = nullptr;
        vertexCount = 0;
    }

    template<typename Type>
    size_t BinarySearchTree<Type>::size() const {
        return vertexCount;
    }

    template<typename Type>
    bool BinarySearchTree<Type>::empty() const {
        return vertexCount == 0;
    }

    template<typename Type>
    void BinarySearchTree<Type>::preorderPrint(std::ostream& output) const {
        traversePreOrder(output, treeRoot);
    }

    template<typename Type>
    void BinarySearchTree<Type>::inorderPrint(std::ostream& output) const {
        traverseInOrder(output, treeRoot);
    }

    template<typename Type>
    void BinarySearchTree<Type>::postorderPrint(std::ostream& output) const {
        traversePostOrder(output, treeRoot);
    }

    template<typename Type>
    void BinarySearchTree<Type>::saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        serializeVertex(file, treeRoot);
        file.close();
    }

    template<typename Type>
    void BinarySearchTree<Type>::loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        clear();
        treeRoot = deserializeVertex(file);
        updateVertexCount();
        file.close();
    }

    template<typename Type>
    void BinarySearchTree<Type>::printStructure(std::ostream& output) const {
        displayTree(treeRoot, output, 0);
    }

}