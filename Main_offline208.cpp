#include <bits/stdc++.h>
#include "HashTable.h"
using namespace std;

static string generateWord(int len){
    string w; w.resize(len);
    for(int i=0;i<len;++i) w[i] = char('a' + (rand()%26));
    return w;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    //freopen("./output1.txt", "w", stdout);

    const int numWord = 10000;        
    const int wordLen = 10;           
    const int SEARCH_SAMPLES = 1000;  

    unordered_set<string> seen;
    vector<string> words;
     words.reserve(numWord);
    while((int)words.size() < numWord){
        string s = generateWord(wordLen);
        if(seen.insert(s).second) words.push_back(std::move(s));
    }

    
    cout << "|-----------------|---------------------------------------------|---------------------------------------------|\n";
    cout << "|                 |                    Hash1                    |                    Hash2                    |\n";
    cout << "|                 |------------------------------|--------------|------------------------------|--------------|\n";
    cout << "|                 |      Number of Collisions    | Average Hits |      Number of Collisions    | Average Hits |\n";
    cout << "|-----------------|------------------------------|--------------|------------------------------|--------------|\n";

    
    {
        
        ChainingHashTable<string,int> chain1(1);
        for(int i=0;i<numWord;++i) chain1.insert(words[i], i+1);
        long long colls1 = chain1.getTotalCollisions(); 
        chain1.resetStart();
        {
            int val=0;
            for(int i=0;i<SEARCH_SAMPLES;++i){ int idx = rand()%numWord; chain1.search(words[idx], val); }
        }
        double avgHits1 = (SEARCH_SAMPLES>0)? (double)chain1.getTotalProbes()/SEARCH_SAMPLES : 0.0;

        
        ChainingHashTable<string,int> chain2(2);
        for(int i=0;i<numWord;++i) chain2.insert(words[i], i+1);
        long long colls2 = chain2.getTotalCollisions();
        chain2.resetStart();
        {
            int val=0;
            for(int i=0;i<SEARCH_SAMPLES;++i){ int idx = rand()%numWord; chain2.search(words[idx], val); }
        }
        double avgHits2 = (SEARCH_SAMPLES>0)? (double)chain2.getTotalProbes()/SEARCH_SAMPLES : 0.0;

        cout << "| " << left << setw(15) << "Chaining Method" << " | "
             << right << setw(28) << colls1 << " | " << right << setw(12) << fixed << setprecision(6) << avgHits1 << " | "
             << right << setw(28) << colls2 << " | " << right << setw(12) << fixed << setprecision(6) << avgHits2 << " |\n";
        cout << "|-----------------|------------------------------|--------------|------------------------------|--------------|\n";
    }

    
    {
        
        DoubleHashingTable<string,int> dh1(1);
        for(int i=0;i<numWord;++i) dh1.insert(words[i], i+1);
        long long colls1 = dh1.getTotalCollisions();
        dh1.resetStart();
        {
            int val=0;
            for(int i=0;i<SEARCH_SAMPLES;++i){ int idx = rand()%numWord; dh1.search(words[idx], val); }
        }
        double avgHits1 = (SEARCH_SAMPLES>0)? (double)dh1.getTotalProbes()/SEARCH_SAMPLES : 0.0;
        DoubleHashingTable<string,int> dh2(2);
        for(int i=0;i<numWord;++i) dh2.insert(words[i], i+1);
        long long colls2 = dh2.getTotalCollisions();
        dh2.resetStart();
        {
            int val=0;
            for(int i=0;i<SEARCH_SAMPLES;++i){ int idx = rand()%numWord; dh2.search(words[idx], val); }
        }
        double avgHits2 = (SEARCH_SAMPLES>0)? (double)dh2.getTotalProbes()/SEARCH_SAMPLES : 0.0;

        cout << "| " << left << setw(15) << "Double Hashing" << " | "
             << right << setw(28) << colls1 << " | " << right << setw(12) << fixed << setprecision(6) << avgHits1 << " | "
             << right << setw(28) << colls2 << " | " << right << setw(12) << fixed << setprecision(6) << avgHits2 << " |\n";
        cout << "|-----------------|------------------------------|--------------|------------------------------|--------------|\n";
    }
    {
       
        CustomProbingTable<string,int> cp1(1, 1,3);
        for(int i=0;i<numWord;++i) cp1.insert(words[i], i+1);
        long long colls1 = cp1.getTotalCollisions();
        cp1.resetStart();
        {
            int val=0;
            for(int i=0;i<SEARCH_SAMPLES;++i){ int idx = rand()%numWord; cp1.search(words[idx], val); }
        }
        double avgHits1 = (SEARCH_SAMPLES>0)? (double)cp1.getTotalProbes()/SEARCH_SAMPLES : 0.0;

        
        CustomProbingTable<string,int> cp2(2, 1, 3);
        for(int i=0;i<numWord;++i) cp2.insert(words[i], i+1);
        long long colls2 = cp2.getTotalCollisions();
        cp2.resetStart();
        {
            int val=0;
            for(int i=0;i<SEARCH_SAMPLES;++i){ int idx = rand()%numWord; cp2.search(words[idx], val); }
        }
        double avgHits2 = (SEARCH_SAMPLES>0)? (double)cp2.getTotalProbes()/SEARCH_SAMPLES : 0.0;

        cout << "| " << left << setw(15) << "Custom Probing" << " | "
             << right << setw(28) << colls1 << " | " << right << setw(12) << fixed << setprecision(6) << avgHits1 << " | "
             << right << setw(28) << colls2 << " | " << right << setw(12) << fixed << setprecision(6) << avgHits2 << " |\n";
        cout << "|-----------------|------------------------------|--------------|------------------------------|--------------|\n";
    }

    return 0;
}
//g++ -std=c++17 -o c Main_offline208.cpp HashTable.cpp ChainingHashTable.cpp DoubleHashingTable.cpp CustomProbingTable.cpp 