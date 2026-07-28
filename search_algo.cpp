#include <chrono>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>

struct SearchResults {
  std::vector<std::string> words;
  int nodesVisited;
  std::chrono::milliseconds searchTime;
};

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
  // vector for auto complete

public:
  Trie() { root = new Trie_node; }
  // insert
  void insert(const std::string &word) {

    Trie_node *cur = root;
    for (const auto &c : word) {
      int idx = c - 'a';

      if (cur->children[idx] == nullptr) {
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
      if (cur->children[idx] == nullptr) {
        return false;
      }
      cur = cur->children[idx];
    }

    if (cur->endOfWord)
      return true;
    return false;
  }
  // search prefix

  bool prefix(std::string word) {
    Trie_node *cur = root;

    for (const auto &c : word) {
      int idx = c - 'a';

      if (cur->children[idx] == nullptr) {
        return false;
      }
      cur = cur->children[idx];
    }

    return true;
  }

  // auto complete return a vector<string>
  // uses dfs to search all branches
  // params -> prefix (string) starting node (pointer)

  void findAllWords(std::string prefix, std::vector<std::string> &wordsFound,
                    int &nodeCount, Trie_node *startingNode = nullptr) {
    // establish the root node
    Trie_node *cur;

    if (startingNode) {
      cur = startingNode;
    } else {
      // no starting node
      cur = root;
      for (const auto &c : prefix) {
        int idx = c - 'a';
        if (!cur->children[idx]) {
          return;
        }
        nodeCount++;
        cur = cur->children[idx];
      }
    }
    // base base
    if (cur->endOfWord)
      wordsFound.push_back(prefix);

    // iterate through all children ndoes
    for (int i{}; i < 26; i++) {
      if (cur->children[i]) {
        // call dfs
        char letter = i + 'a';
        nodeCount++;
        findAllWords(prefix + letter, wordsFound, nodeCount, cur->children[i]);
      }
    }
  }

  SearchResults autoComplete(std::string start) {
    std::vector<std::string> wordsFound;
    int nodeCount{};
    auto startTime = std::chrono::steady_clock::now();
    findAllWords(start, wordsFound, nodeCount);
    auto endTime = std::chrono::steady_clock::now();
    auto duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);

    return {wordsFound, nodeCount, duration_ms};
  }
};

// ===== DISPLAY TOP WORDS FUNCTION ======

void displayTopXWords(SearchResults searchResults, int limit) {
  if (limit > searchResults.words.size())
    limit = searchResults.words.size();

  for (int i{}; i < limit; i++) {
    std::cout << i + 1 << ". " << searchResults.words[i] << '\n';
  }
}

// ===== display UI ========
void displayUi() {
  std::string searchQuery;
  std::cout << "Search    " << "[";
  std::cin >> searchQuery;
}

// ==== loadwords ====
void loadWords(Trie &trie, const std::string &fileName) {
  std::ifstream file(fileName);

  if (!file.is_open()) {
    std::cerr << "Filed to open file: " << fileName << '\n';
    return;
  }

  std::string word;

  while (std::getline(file, word)) {
    if (!word.empty() && word.back() == '\r') {
      word.pop_back();
    }
    if (!word.empty()) {
      trie.insert(word);
    }
  }
}

int main() {

  // Agenda
  // Make it so user input affect the search aglorithm, not hardcoded

  Trie trie;
  loadWords(trie, "words_alpha.txt");
  SearchResults test = trie.autoComplete("c");
  displayTopXWords(test, 10);

  std::cout << "Nodes visited: " << test.nodesVisited << '\n';

  std::cout << "Words visited: " << test.words.size() << '\n';

  std::cout << "Execution Time (ms): " << test.searchTime.count() << '\n';
  // ========= new code
}
