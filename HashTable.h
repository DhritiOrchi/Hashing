#ifndef HASHTABLE_H
#define HASHTABLE_H
#include<bits/stdc++.h>
using namespace std;

template <typename K,typename V>
class HashTable{
 protected:
  int tableSize;
  int elementNumber;
  int initialSize;
  double maxLoadFactor;
  double minLoadFactor;
  int insertionsSinceExpansion;
  int deletionsSinceCompaction;
  int totalCollisions;
  int totalProbes;
  int rehashingCollisions; 
  int nAtLastExpand;
  int nAtLastCompact;
  enum ResizeReason { None, Expansion, Compaction };
  ResizeReason resizeReason;
  virtual int hash1(const K& key )const=0;
  virtual int hash2(const K& key) const=0;
  virtual int auxHash(const K& key )const=0;
  bool isPrime(int n)const;
  int nextPrime(int n)const;
  int prevPrime(int n )const;
  bool shouldExpand()const;
  bool shouldCompact()const;
  virtual void resize(int newSize)=0;
 public:
  HashTable(int initSize=13,double maxLF=.5,double minLf=.25);
  virtual ~HashTable() {}
  virtual bool insert(const K& key,const V& value )=0;
  virtual bool search(const K& key ,V& value )=0;
  virtual bool remove(const K& key)=0;
  int getSize()const { return tableSize; }
  int getElementNUmber()const{ return elementNumber; }
  double getLoadFactor()const{ return (double)elementNumber/tableSize; }
  int getTotalCollisions()const { return totalCollisions; }
  int getTotalProbes()const{ return totalProbes; }
  int getRehashingCollisions() const { return rehashingCollisions; }
  void resetStart()
  {
    totalCollisions=0;
    totalProbes=0;
    rehashingCollisions=0;
  }
};

template <typename K,typename V>
class ChainingHashTable: public HashTable<K,V>{
 private:
  struct Node {
    K key; V value; Node* next;
    Node(const K& k,const V& v):key(k),value(v),next(nullptr) {}
  };
  vector<Node *>table;
  int hashChoice;
  int getHash(const K& key )const;
  void resize(int newSize)override;

 protected:
  int hash1(const K& key )const override;
  int hash2(const K& key )const override;
  int auxHash(const K& key)const override;

 public:
  ChainingHashTable(int hashChoice=1,int initSize=13);
  ~ChainingHashTable();
  bool insert(const K& key,const V& value )override;
  bool search(const K& key , V& value )override;
  bool remove(const K& key )override;
};

template <typename K,typename V>
class DoubleHashingTable:public HashTable<K,V>{
 private:
  struct Entry{
    K key; V value; bool occupied; bool deleted;
    Entry():occupied(false),deleted(false){}
  };
  vector<Entry>table;
  int hashChoice;
  int getHash(const K& key,int i)const;
  void resize(int newSize )override;

 protected:
  int hash1(const K& key )const override;
  int hash2(const K& key )const override;
  int auxHash(const K& key )const override;

 public:
  DoubleHashingTable(int hashChoice=1,int initSize=13);
  bool insert(const K& key,const V& value )override;
  bool search(const K& key, V& value) override;
  bool remove(const K& key) override;
};

template<typename K,typename V>
class CustomProbingTable: public HashTable<K,V>{
 private:
  struct Entry{
    K key; V value; bool occupied; bool deleted;
    Entry():occupied(false),deleted(false){}
  };
  vector<Entry>table;
  int hashChoice;
  int C1,C2;
  int getHash(const K& key,int t)const;
  void resize(int newSize)override;

 protected:
  int hash1(const K& key )const override;
  int hash2(const K& key)const override;
  int auxHash(const K& key)const override;

 public:
  CustomProbingTable(int hashChoice=1,int c1=1,int c2=3,int initSize=13);
  bool insert(const K& key ,const V& value )override;
  bool search(const K& key ,V& value )override;
  bool remove(const K& key)override;
};

#endif