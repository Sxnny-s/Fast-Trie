#include <cstddef>
#include <iostream>
#include <string>

// goal make an auto complete using a hand rolled trie.

// Trie node Class
class Trie_node {
  // Trie node which holds an array of size 26 and an indicator for end of word
private:
public:
  bool endOfWord = {};
  Trie_node *children[26] = {};
};

// Trie Class
class Trie {
private:
  Trie_node *root;
  // constructor
  Trie() { root = new Trie_node; }

public:
  // insert
  void insert(std::string &word) {
    Trie_node *cur = root;
    for (const auto &c : word) {
      int idx = c - 'a';

      if (cur->children[idx] == std::nullptr_t) {
        cur->children[idx] = new Trie_node();
      }
      cur = cur->children[idx];
    }
    cur->endOfWord = true;
  }

  // remove

  // search
  bool search(std::string word) {
    Trie_node *cur = root;
    for (const auto &c : word) {
      int idx = c - 'a';
      if (cur->children[idx] == std::nullptr_t) {
        return false;
      }
      cur = cur->children[idx];
    }

    if (cur->endOfWord)
      return true;
  }

  // search prefix
  bool starts_with(std::string prefix) {}
}



int main(){

  std::cout << "Hello World";
}
