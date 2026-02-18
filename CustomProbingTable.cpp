#include "HashTable.h"

template <typename K, typename V>
CustomProbingTable<K, V>::CustomProbingTable(int hashChoice, int c1, int c2, int initSize)
 : HashTable<K, V>(initSize), hashChoice(hashChoice), C1(c1), C2(c2) {
  table.resize(this->tableSize);
}
template <>
int CustomProbingTable<std::string, int>::hash1(const std::string& key) const {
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
int CustomProbingTable<std::string, int>::hash2(const std::string& key) const {
  unsigned long hash = 5381;
  for (char c : key) hash = ((hash << 5) + hash) + c;
  return (int)(hash % this->tableSize);
}
template <>
int CustomProbingTable<std::string, int>::auxHash(const std::string& key) const {
  unsigned long hash = 0;
  for (char c : key) hash += c;
  return (int)((hash % (this->tableSize - 1)) + 1);
}
template <typename K, typename V>
int CustomProbingTable<K, V>::getHash(const K& key, int i) const {
  int h = (hashChoice == 1) ? hash1(key) : hash2(key);
  int aux = auxHash(key);
  long long probe = ( (long long)h + (long long)C1 * i * aux + (long long)C2 * i * i ) % this->tableSize;
  if (probe < 0) probe += this->tableSize;
  return (int)probe;
}
template <typename K, typename V>
bool CustomProbingTable<K, V>::insert(const K& key, const V& value) {
  int i = 0;
  int firstDeletedIndex = -1;
  bool collisionOccurred = false;

  while (i < this->tableSize) {
    int index = getHash(key, i);
    if (!table[index].occupied) {
      int insertIndex = (firstDeletedIndex != -1) ? firstDeletedIndex : index;
      table[insertIndex].key = key;
      table[insertIndex].value = value;
      table[insertIndex].occupied = true;
      table[insertIndex].deleted = false;

      if (collisionOccurred) this->totalCollisions++;
      this->elementNumber++;
      this->insertionsSinceExpansion++;

      if (this->shouldExpand()) {
        this->resizeReason = HashTable<K,V>::ResizeReason::Expansion;
        int newSize = this->nextPrime(2 * this->tableSize);
        resize(newSize);
      }
      return true;
    }
    if (table[index].deleted && firstDeletedIndex == -1) {
      firstDeletedIndex = index;
    }
    if (table[index].occupied && !table[index].deleted && table[index].key == key) {
      return false;
    }
    if (i == 0 && table[index].occupied) {
      collisionOccurred = true;
    }
    i++;
  }
  return false;
}

template <typename K, typename V>
bool CustomProbingTable<K, V>::search(const K& key, V& value) {
  int i = 0;
  int probes = 0;
  while (i < this->tableSize) {
    int index = getHash(key, i);
    //cout<<index<<" ";
    probes++;
    if (!table[index].occupied && !table[index].deleted) {
      this->totalProbes += probes;
      return false;
    }
    if (table[index].occupied && !table[index].deleted && table[index].key == key) {
      value = table[index].value;
      this->totalProbes += probes;
      return true;
    }
    i++;
  }
  this->totalProbes += probes;
  return false;
}

template <typename K, typename V>
bool CustomProbingTable<K, V>::remove(const K& key) {
  int i = 0;
  while (i < this->tableSize) {
    int index = getHash(key, i);
    if (!table[index].occupied && !table[index].deleted) {
      return false;
    }
    if (table[index].occupied && !table[index].deleted && table[index].key == key) {
      table[index].deleted = true;
      this->elementNumber--;
      this->deletionsSinceCompaction++;

      if (this->shouldCompact()) {
        this->resizeReason = HashTable<K,V>::ResizeReason::Compaction;
        int newSize = this->prevPrime(this->tableSize / 2);
        resize(newSize);
      }
      return true;
    }
    i++;
  }
  return false;
}

template <typename K, typename V>
void CustomProbingTable<K, V>::resize(int newSize) {
  vector<Entry> oldTable = table;
  int oldSize = this->tableSize;

  this->tableSize = newSize;
  table.clear();
  table.resize(newSize);

  this->elementNumber = 0;

  for (int i = 0; i < oldSize; i++) {
    if (oldTable[i].occupied && !oldTable[i].deleted) {
      K key = oldTable[i].key;
      V value = oldTable[i].value;

      int probe = 0;
      while (probe < this->tableSize) {
        int index = getHash(key, probe);
        if (!table[index].occupied) {
          table[index].key = key;
          table[index].value = value;
          table[index].occupied = true;
          table[index].deleted = false;

          if (probe > 0) {
            this->rehashingCollisions++;
            this->totalCollisions++;
          }
          this->elementNumber++;
          break;
        }
        probe++;
      }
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

template class CustomProbingTable<std::string, int>;