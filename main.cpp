#include <bits/stdc++.h>
using namespace std;

string toLower(string s) {
    for (char &c : s) c = tolower(c);
    return s;
}

int main() {
    ifstream file("input.txt");
    if (!file) {
        cout << "Error: input.txt not found.\n";
        return 0;
    }

    vector<string> lines;
    string line;

    while (getline(file, line)) {
        lines.push_back(line);
    }

    string word;
    cout << "Enter word to search: ";
    cin >> word;

    string target = toLower(word);
    int totalCount = 0;

    cout << "\n--- Matching Lines ---\n";

    for (auto &l : lines) {
        string lowerLine = toLower(l);

        if (lowerLine.find(target) != string::npos) {
            cout << l << "\n";

            stringstream ss(lowerLine);
            string w;

            while (ss >> w) {
                // Remove punctuation
                w.erase(remove_if(w.begin(), w.end(), ::ispunct), w.end());
                if (w == target) totalCount++;
            }
        }
    }

    cout << "\nTotal occurrences: " << totalCount << "\n";

    return 0;
}