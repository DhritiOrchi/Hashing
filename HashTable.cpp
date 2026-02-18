#include "HashTable.h"

template <typename K, typename V>
HashTable<K, V>::HashTable(int initSize, double maxLF, double minLF)
 : tableSize(initSize), elementNumber(0), initialSize(initSize),
   maxLoadFactor(maxLF), minLoadFactor(minLF),
   insertionsSinceExpansion(0), deletionsSinceCompaction(0),
   totalCollisions(0), totalProbes(0), rehashingCollisions(0),
   nAtLastExpand(0), nAtLastCompact(0),
   resizeReason(ResizeReason::None) 
{
}

template <typename K, typename V>
bool HashTable<K, V>::isPrime(int n) const {
if (n <= 1) return false;
if (n <= 3) return true;
if (n % 2 == 0 || n % 3 == 0) return false;
for (int i = 5; i * i <= n; i += 6) {
  if (n % i == 0 || n % (i + 2) == 0) return false;
}
return true;
}

template <typename K, typename V>
int HashTable<K, V>::nextPrime(int n) const {
if (n <= 1) return 2;
int prime = n;
bool found = false;
while (!found) {
  prime++;
  if (isPrime(prime)) found = true;
}
return prime;
}

template <typename K, typename V>
int HashTable<K, V>::prevPrime(int n) const {
if (n <= 2) return 2;
int prime = n;
bool found = false;
while (!found && prime > 2) {
  prime--;
  if (isPrime(prime)) found = true;
}
return prime;
}
template <typename K, typename V>
bool HashTable<K, V>::shouldExpand() const {
return (getLoadFactor() > maxLoadFactor) &&
      (insertionsSinceExpansion >= (nAtLastExpand / 2));
}
template <typename K, typename V>
bool HashTable<K, V>::shouldCompact() const {
return (getLoadFactor() < minLoadFactor) &&
      (tableSize > initialSize) &&
      (deletionsSinceCompaction >= (nAtLastCompact / 2));
}

template class HashTable<std::string, int>;