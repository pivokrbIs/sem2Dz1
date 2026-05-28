#include "header.hpp"

int main() {
    using namespace data_structures;

    BinarySearchTree<int> bst;

    bst.add(50);
    bst.add(30);
    bst.add(70);
    bst.add(20);
    bst.add(40);
    bst.add(60);
    bst.add(80);

    std::cout << "In-order: ";
    bst.inorderPrint();
    std::cout << std::endl;

    std::cout << "Tree size: " << bst.size() << std::endl;
    std::cout << "Find 40: " << (bst.search(40) ? "yes" : "no") << std::endl;

    bst.remove(30);
    std::cout << "After removing 30: ";
    bst.inorderPrint();
    std::cout << std::endl;

    return 0;
}