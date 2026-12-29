#include <bst/BST.h>

#include <random>
#include <set>
#include <sstream>
#include <string>

static int failures = 0;

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "line " << __LINE__ << ": " #condition "\n"; \
            ++failures; \
        } \
    } while (false)

template<class T>
std::string inorder(const BST<T> &tree) {
    std::ostringstream os;
    tree.inorder(os);
    return os.str();
}

void fill(BST<int> &tree) {
    for (int value: {8, 14, 6, 7, 3, 21})
        tree.insert(value);
}

void testEmpty() {
    BST<int> tree;
    CHECK(tree.size() == 0);
    CHECK(tree.height() == 0);
    CHECK(tree.search(1) == nullptr);
    CHECK(!tree.remove(1));
    CHECK(inorder(tree) == "Inorder: \n");
}

void testTraversals() {
    BST<int> tree;
    fill(tree);
    std::ostringstream pre, post;
    tree.preorder(pre);
    tree.postorder(post);
    CHECK(inorder(tree) == "Inorder: 3 6 7 8 14 21 \n");
    CHECK(pre.str() == "Preorder: 8 6 3 7 14 21 \n");
    CHECK(post.str() == "Postorder: 3 7 6 21 14 8 \n");
}

void testSearch() {
    BST<int> tree;
    fill(tree);
    CHECK(tree.size() == 6);
    CHECK(tree.height() == 3);
    for (int value: {8, 14, 6, 7, 3, 21})
        CHECK(tree.search(value) != nullptr && tree.search(value)->data == value);
    CHECK(tree.search(0) == nullptr);

    std::ostringstream os;
    os << tree.search(0) << " " << tree.search(8);
    CHECK(os.str() == "null 8");
}

void testRemove() {
    BST<int> tree;
    fill(tree);
    CHECK(tree.remove(3)); // leaf
    CHECK(inorder(tree) == "Inorder: 6 7 8 14 21 \n");
    CHECK(tree.remove(14)); // one child
    CHECK(inorder(tree) == "Inorder: 6 7 8 21 \n");
    CHECK(tree.remove(8)); // root with two children
    CHECK(inorder(tree) == "Inorder: 6 7 21 \n");
    CHECK(!tree.remove(8));
    CHECK(tree.size() == 3);
}

void testOtherTypes() {
    BST<std::string> tree;
    for (const char *word: {"tree", "binary", "search"})
        tree.insert(word);
    CHECK(tree.remove("tree"));
    CHECK(inorder(tree) == "Inorder: binary search \n");
}

void testAgainstMultiset() {
    std::mt19937 random(42);
    BST<int> tree;
    std::multiset<int> expected;
    for (int i = 0; i < 20000; ++i) {
        const int value = static_cast<int>(random() % 300);
        if (random() % 2) {
            tree.insert(value);
            expected.insert(value);
        } else {
            const auto it = expected.find(value);
            CHECK(tree.remove(value) == (it != expected.end()));
            if (it != expected.end())
                expected.erase(it);
        }
        CHECK(tree.size() == static_cast<int>(expected.size()));
        CHECK((tree.search(value) != nullptr) == (expected.count(value) > 0));
        if (i % 500 == 0) {
            std::ostringstream os;
            os << "Inorder: ";
            for (int item: expected)
                os << item << " ";
            os << "\n";
            CHECK(inorder(tree) == os.str());
        }
    }
}

void testDegenerate() {
    BST<int> tree;
    for (int i = 0; i < 5000; ++i)
        tree.insert(i);
    CHECK(tree.height() == 5000);
    CHECK(tree.search(4999) != nullptr);
}

struct Counted {
    static inline int live = 0;
    int value;

    Counted(int value) : value(value) { ++live; }
    Counted(const Counted &other) : value(other.value) { ++live; }
    Counted &operator=(const Counted &) = default;
    ~Counted() { --live; }

    bool operator<(const Counted &other) const { return value < other.value; }
    bool operator==(const Counted &other) const { return value == other.value; }
};

void testMemory() {
    {
        BST<Counted> tree;
        for (int value: {8, 14, 6, 7, 3, 21, 10, 7})
            tree.insert(value);
        CHECK(Counted::live == 8);
        tree.remove(8);
        tree.remove(7);
        CHECK(Counted::live == 6);
    }
    CHECK(Counted::live == 0);
}

int main() {
    testMemory();
    testEmpty();
    testTraversals();
    testSearch();
    testRemove();
    testOtherTypes();
    testAgainstMultiset();
    testDegenerate();
    if (failures == 0)
        std::cout << "All tests passed\n";
    return failures == 0 ? 0 : 1;
}
