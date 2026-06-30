#include <bits/stdc++.h>
using namespace std;

int main() {

    // Document paths
    vector<string> files = {
        "documents/doc1.txt",
        "documents/doc2.txt",
        "documents/doc3.txt",
        "documents/doc4.txt",
        "documents/doc5.txt"
    };

    // Inverted index: word -> (docId -> frequency)
    unordered_map<string, unordered_map<int, int>> index;

    // -----------------------------
    // STEP 1: Build inverted index
    // -----------------------------
    for (int docId = 0; docId < files.size(); docId++) {
        ifstream file(files[docId]);
        string word;
        while (file >> word) {
            for (char &c : word) {
                if (ispunct(c)) c = ' ';
                else c = tolower(c);
            }
            index[word][docId]++;
        }
        file.close();
    }

    // -----------------------------
    // STEP 2: Take user query
    // -----------------------------
    cout << "Enter search query: ";
    string query;
    getline(cin, query);

    // -----------------------------
    // STEP 3: Score documents
    // -----------------------------
    unordered_map<int, int> score;
    string word;
    stringstream ss(query);
    while (ss >> word) {
        for (char &c : word) {
            if (ispunct(c)) c = ' ';
            else c = tolower(c);
        }
        if (index.count(word)) {
            for (auto &doc : index[word]) {
                score[doc.first] += doc.second;
            }
        }
    }

    // -----------------------------
    // STEP 4: Rank documents
    // -----------------------------
    vector<pair<int, int>> results; // (score, docId)
    for (auto &s : score) {
        results.push_back({s.second, s.first});
    }
    sort(results.rbegin(), results.rend());

    // -----------------------------
    // STEP 5: Display results
    // -----------------------------
    cout << "\nSearch Results:\n";
    for (auto &res : results) {
        int docId = res.second;
        int docScore = res.first;
        cout << "Document " << docId
             << " | Score: " << docScore << "\n";
        cout << "  Reason:\n";

        // Explain using ONLY query words
        stringstream qs(query);
        string qw;
        while (qs >> qw) {
            for (char &c : qw) {
                if (ispunct(c)) c = ' ';
                else c = tolower(c);
            }
            if (index.count(qw) && index[qw].count(docId)) {
                cout << "    - " << qw
                     << " (" << index[qw][docId] << " times)\n";
            }
        }
        cout << "\n";
    }

    return 0;
}
