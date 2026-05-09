#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Converts a string to lowercase so searches can be case-insensitive.
string toLower(string text) {
    transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
        return static_cast<char>(tolower(c));
    });
    return text;
}

// Counts how many times the search text appears inside one line.
int countOccurrences(const string &text, const string &target) {
    if (target.empty()) return 0;

    int count = 0;
    size_t position = text.find(target);

    // Move forward by the search text length to count non-overlapping matches.
    while (position != string::npos) {
        count++;
        position = text.find(target, position + target.length());
    }

    return count;
}

int main() {
    // Open the text file that the program will search through.
    ifstream file("input.txt");
    if (!file) {
        cerr << "Error: input.txt not found.\n";
        return 1;
    }

    // Load all lines once so the user can run many searches without reopening the file.
    vector<string> lines;
    string line;

    while (getline(file, line)) {
        lines.push_back(line);
    }

    string query;
    cout << "Text Search Engine\n";
    cout << "Type a word or phrase to search. Type exit to quit.\n";

    // Keep asking for searches until the user types "exit".
    while (true) {
        cout << "\nSearch> ";
        getline(cin, query);

        // Lowercase the command check so EXIT, Exit, and exit all work.
        if (toLower(query) == "exit") {
            cout << "Goodbye.\n";
            break;
        }

        if (query.empty()) {
            cout << "Search text cannot be empty.\n";
            continue;
        }

        // Convert the search query once, then compare it with lowercase versions of each line.
        const string target = toLower(query);
        int totalCount = 0;
        bool foundAnyMatch = false;

        cout << "\n--- Matching Lines ---\n";

        // Search every line and print only the lines that contain at least one match.
        for (size_t i = 0; i < lines.size(); i++) {
            const string lowerLine = toLower(lines[i]);
            const int lineCount = countOccurrences(lowerLine, target);

            if (lineCount > 0) {
                foundAnyMatch = true;
                totalCount += lineCount;
                cout << "Line " << i + 1 << " (" << lineCount << " match";
                if (lineCount != 1) cout << "es";
                cout << "): " << lines[i] << "\n";
            }
        }

        // Show a clear message when the query does not appear anywhere in the file.
        if (!foundAnyMatch) {
            cout << "No matching lines found.\n";
        }

        cout << "\nTotal occurrences: " << totalCount << "\n";
    }

    return 0;
}
