#include <cstdint>
#include <iostream>
#include <set>

template <typename T>
struct Data{
    T data;
    Data<T>* left = nullptr;
    Data<T>* right = nullptr;

    explicit Data(T val) : data(val) {}
};

template<typename T>
class Tree {
private:
    alignas(Data<T>) std::byte buf[sizeof(Data<T>) * 1024]{};
    Data<T>* root = nullptr;
    size_t size = 0;

public:
    ~Tree()
    {

    }

    auto push(T x) noexcept -> void // use forward
    {
        Data<T>** node = &root;
        if (size == 0)
        {
            *node = new (buf + size * (sizeof(Data<T>))) Data<T>(x);
            ++size;
        }
        else
        {
            while (*node != nullptr)
            {
                if (x < (*node)->data)
                    node = &((*node)->left);
                else
                    node = &((*node)->right);
            }
            *node = new (buf + size * (sizeof(Data<T>))) Data<T>(x);
            ++size;
        }

    }

    auto erase(Data<T>* node) -> void
    {

    }

    auto find(T x) -> Data<T>*
    {
        if (root == nullptr)
            return nullptr;
        Data<T>* node = root;
        while (node != nullptr)
        {
            if (node->data == x)
                return node;
            if (x < node->data)
                node = node->left;
            else
                node = node->right;
        }
        return nullptr;
    }

    auto show(Data<T>* node) -> void
    {
        if (node->left != nullptr)
            show(node->left);
        if (node->right != nullptr)
            show(node->right);
        std::cout << node->data << " ";
    }

    auto getRoot() -> Data<T>*
    {
        return root;
    }
};


int main() {
    Tree<int> tree;
    tree.push(5);
    tree.push(6);
    tree.push(4);
    // for (auto i = 20; i > 0; --i)
    // {
    //     tree.push(i);
    // }
    // std::cout << tree[0];
    tree.show(tree.getRoot());
    std::cout << tree.find(4)->data;
    return 0;
}