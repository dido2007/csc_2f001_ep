#ifndef TREEMAP_H
#define TREEMAP_H

#include <cstdlib>
#include <iostream>
#include <string>

template <class K, class V>
struct treemap_t {
    struct pair_t {
        K key;
        V value;
    };

    struct node_t : pair_t {
        node_t* parent;
        node_t* left;
        node_t* right;

        node_t(node_t* parent)
            : pair_t {}, parent(parent), left(nullptr), right(nullptr) {}
    };

    struct iterator_t {
        node_t* cur;

        iterator_t(node_t* root) : cur(root) {
            while (cur != nullptr && cur->left != nullptr) {
                cur = cur->left;
            }
        }

        iterator_t& operator++() {
            next();
            return *this;
        }

        bool operator!=(const iterator_t& it) const {
            return cur != it.cur;
        }

        pair_t& operator*() {
            return *cur;
        }

        void next() {
            if (cur == nullptr) {
                return;
            }

            if (cur->right != nullptr) {
                cur = cur->right;
                while (cur->left != nullptr) {
                    cur = cur->left;
                }
            }
            else {
                while (cur->parent != nullptr && cur == cur->parent->right) {
                    cur = cur->parent;
                }
                cur = cur->parent;
            }
        }
    };

    node_t* root;

    treemap_t() : root(nullptr) {}

    node_t* lookup(node_t** pcur, node_t* parent, const K* key, bool create) {
        if (*pcur == nullptr) {
            if (!create) {
                return nullptr;
            }
            *pcur = new node_t { parent };
            (*pcur)->key = *key;
        }

        node_t* cur = *pcur;
        if (*key == cur->key) {
            return cur;
        }
        if (*key < cur->key) {
            return lookup(&cur->left, cur, key, create);
        }
        return lookup(&cur->right, cur, key, create);
    }

    void set_at(const K& key, const V& value) {
        node_t* node = lookup(&root, nullptr, &key, true);
        node->value = value;
    }

    V& at(const K& key) {
        node_t* node = lookup(&root, nullptr, &key, false);
        if (node == nullptr) {
            std::cout << "Error: key not found" << std::endl;
            exit(1);
        }
        return node->value;
    }

    V& operator[](const K& key) {
        return lookup(&root, nullptr, &key, true)->value;
    }

    void display(node_t* cur, std::string prefix) {
        if (cur == nullptr) {
            return;
        }
        display(cur->left, prefix + "  ");
        std::cout << prefix << "(" << cur->key << ", " << cur->value << ")" << std::endl;
        display(cur->right, prefix + "  ");
    }

    void display() {
        display(root, "");
    }

    iterator_t begin() {
        return iterator_t { root };
    }

    iterator_t end() {
        return iterator_t { nullptr };
    }
};

#endif
