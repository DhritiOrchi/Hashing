#include <bits/stdc++.h>
#include "HashTable.h"
using namespace std;

/*
  Uses your ChainingHashTable<string,int> to implement:
    - Intersection (A ∩ B)
    - Union (A ∪ B)
    - Difference (A − B)
  Input/Output format follows the "Hashing Online - C1+C2" handout.
*/

static void print_line(const string& title, const vector<int>& arr) {
    cout << title;
    if (!arr.empty()) {
        cout << " ";
        for (size_t i = 0; i < arr.size(); ++i) {
            if (i) cout << " ";
            cout << arr[i];
        }
    }
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // ---- Read input as per the PDF ----
    int nA; 
    if (!(cin >> nA)) return 0;                // size of A
    vector<int> A(nA);
    for (int i = 0; i < nA; ++i) cin >> A[i];

    int nB;
    cin >> nB;                                  // size of B
    vector<int> B(nB);
    for (int i = 0; i < nB; ++i) cin >> B[i];

    // ---- Build a hash set for B for fast membership tests ----
    // Use Hash1 (hashChoice=1). You can switch to 2 to compare.
    ChainingHashTable<string,int> setB(/*hashChoice=*/1);

    for (int x : B) {
        // value can be dummy; we use presence only
        setB.insert(to_string(x), 1);
    }

    // ---- Results and "seen" sets for uniqueness ----
    vector<int> interVec, unionVec, diffVec;

    // Keep seen tables to avoid duplicates in the outputs
    ChainingHashTable<string,int> seenInter(1);
    ChainingHashTable<string,int> seenUnion(1);
    ChainingHashTable<string,int> seenDiff(1);

    int tmp;

    // ---- Intersection A ∩ B ----
    for (int x : A) {
        const string k = to_string(x);
        // if x is in B and not yet added to intersection
        if (setB.search(k, tmp)) {
            if (seenInter.insert(k, 1)) {
                interVec.push_back(x);
            }
        }
    }

    // ---- Union A ∪ B ----
    // Insert all of A first; push when we see a new element
    for (int x : A) {
        const string k = to_string(x);
        if (seenUnion.insert(k, 1)) {
            unionVec.push_back(x);
        }
    }
    // Then add unique elements from B
    for (int x : B) {
        const string k = to_string(x);
        if (seenUnion.insert(k, 1)) {
            unionVec.push_back(x);
        }
    }

    // ---- Difference A − B ----
    for (int x : A) {
        const string k = to_string(x);
        if (!setB.search(k, tmp)) {
            if (seenDiff.insert(k, 1)) {
                diffVec.push_back(x);
            }
        }
    }

    // (Optional) Sort outputs if you prefer deterministic ordering like the sample.
    // The PDF says order doesn't matter, but the sample is sorted. Uncomment if needed.
    // sort(interVec.begin(), interVec.end());
    // sort(unionVec.begin(), unionVec.end());
    // sort(diffVec.begin(), diffVec.end());

    // ---- Print exactly as the sample shows ----
    print_line("Intersection:", interVec);
    print_line("Union:",        unionVec);
    print_line("Diff (A-B):",   diffVec);

    return 0;
}
//g++ -std=c++17 -o Offline OfflineC.cpp HashTable.cpp ChainingHashTable.cpp DoubleHashingTable.cpp CustomProbingTable.cpp WordGenerator.cpp