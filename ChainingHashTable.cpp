#include "HashTable.h"

template <typename K, typename V>
ChainingHashTable<K, V>::ChainingHashTable(int hashChoice, int initSize)
 : HashTable<K, V>(initSize), hashChoice(hashChoice) {
  table.resize(this->tableSize, nullptr);
}

template <typename K, typename V>
ChainingHashTable<K, V>::~ChainingHashTable() {
for (int i = 0; i < this->tableSize; i++) {
  Node* current = table[i];
  while (current != nullptr) {
    Node* temp = current;
    current = current->next;
    delete temp;
  }
}
}
template <>
int ChainingHashTable<string, int>::hash1(const string& key) const {
unsigned long hash = 0;
const int p = 31;
const int m = this->tableSize;
long p_pow = 1;
for (char c : key) {
  hash = (hash + (c - 'a' + 1) * p_pow) % m;
  p_pow = (p_pow * p) % m;
}
return (int)hash;
}

template <>
int ChainingHashTable<string, int>::hash2(const string& key) const {
  unsigned long hash = 5381;
  for (char c : key) hash = ((hash << 5) + hash) + c;
  return (int)(hash % this->tableSize);
}

template <>
int ChainingHashTable<string, int>::auxHash(const string& key) const {
unsigned long hash = 0;
for (char c : key) hash += c;
return (int)((hash % (this->tableSize - 1)) + 1);
}

template <typename K, typename V>
int ChainingHashTable<K, V>::getHash(const K& key) const {
  return (hashChoice == 1) ? hash1(key) : hash2(key);
}

template <typename K, typename V>
bool ChainingHashTable<K, V>::insert(const K& key, const V& value) {
int index = getHash(key);
Node* current = table[index];
bool collision = (current != nullptr);
while (current != nullptr) {
  if (current->key == key) return false;
  current = current->next;
}
Node* newNode = new Node(key, value);
newNode->next = table[index];
table[index] = newNode;
if (collision) this->totalCollisions++;
this->elementNumber++;
this->insertionsSinceExpansion++;
if (this->shouldExpand()) {
  this->resizeReason = HashTable<K,V>::ResizeReason::Expansion;
  int newSize = this->nextPrime(2 * this->tableSize);
  resize(newSize);
}
return true;
}

template <typename K, typename V>
bool ChainingHashTable<K, V>::search(const K& key, V& value) {
  int index = getHash(key);
  Node* current = table[index];
  int probes = 0;
  while (current != nullptr) {
    probes++;
    if (current->key == key) {
      value = current->value;
      this->totalProbes += probes;
      return true;
    }
    current = current->next;
  }
  this->totalProbes += probes;
  return false;
}

template <typename K, typename V>
bool ChainingHashTable<K, V>::remove(const K& key) {
  int index = getHash(key);
  Node* current = table[index];
  Node* prev = nullptr;

  while (current != nullptr) {
    if (current->key == key) {
      if (prev == nullptr) table[index] = current->next;
      else prev->next = current->next;

      delete current;
      this->elementNumber--;
      this->deletionsSinceCompaction++;

      if (this->shouldCompact()) {
        this->resizeReason = HashTable<K,V>::ResizeReason::Compaction;
        int newSize = this->prevPrime(this->tableSize / 2);
        resize(newSize);
      }
      return true;
    }
    prev = current;
    current = current->next;
  }
  return false;
}

template <typename K, typename V>
void ChainingHashTable<K, V>::resize(int newSize) {
  vector<Node*> oldTable = table;
  int oldSize = this->tableSize;

  this->tableSize = newSize;
  table.clear();
  table.resize(newSize, nullptr);
  int oldElements = this->elementNumber;
  this->elementNumber = 0;
  for (int i = 0; i < oldSize; i++) {
    Node* current = oldTable[i];
    while (current != nullptr) {
      int index = getHash(current->key);
      if (table[index] != nullptr) {
        this->rehashingCollisions++;
        this->totalCollisions++;
      }
      Node* newNode = new Node(current->key, current->value);
      newNode->next = table[index];
      table[index] = newNode;
      this->elementNumber++;

      Node* temp = current;
      current = current->next;
      delete temp;
    }
  }
  if (this->resizeReason == HashTable<K,V>::ResizeReason::Expansion) {
    this->nAtLastExpand = this->elementNumber;
    this->insertionsSinceExpansion = 0;
  } else if (this->resizeReason == HashTable<K,V>::ResizeReason::Compaction) {
    this->nAtLastCompact = this->elementNumber;
    this->deletionsSinceCompaction = 0;
  }
  this->resizeReason = HashTable<K,V>::ResizeReason::None;
}

template class ChainingHashTable<string, int>;