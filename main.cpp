#include <cassert>
#include <iomanip>
#include <iostream>

int calculateScore(int base, int missingTasks) {
    int raw = base - 8 * missingTasks;
    if (raw < 0) {
        return 0;
    }
    return raw;
}

const char* classifyRecord(int score, int missingTasks) {
    if (score < 50) {
        return "below threshold";
    }
    if (score >= 75 && missingTasks == 0) {
        return "high score without missing tasks";
    }
    return "threshold reached";
}

bool isSearchMatch(int score) {
    return score >= 50;
}

void runSelfChecks() {
    assert(calculateScore(90, 0) == 90);
    assert(calculateScore(70, 2) == 54);
    assert(calculateScore(40, 1) == 32);
    assert(calculateScore(20, 3) == 0);
    assert(calculateScore(0, 4) == 0);
    assert(calculateScore(100, 0) == 100);

    assert(!isSearchMatch(49));
    assert(isSearchMatch(50));
}

bool readRecordCount(int& recordCount) {
    while (true) {
        std::cout << "Number of records N (1..30): ";
        if (!(std::cin >> recordCount)) {
            if (std::cin.eof()) {
                std::cerr << "Incomplete input: EOF reached before N was read.\n";
            }
            else {
                std::cerr << "Format error: N must be an integer.\n";
            }
            return false;
        }
        if (recordCount < 1 || recordCount > 30) {
            std::cerr << "Range error: N must be between 1 and 30. Please enter N again.\n";
            continue;
        }
        return true;
    }
}

bool readValidRecord(int recordNumber, int& base, int& missingTasks) {
    while (true) {
        std::cout << "Record " << recordNumber
            << " (base 0..100, missingTasks 0..4): ";
        if (!(std::cin >> base >> missingTasks)) {
            if (std::cin.eof()) {
                std::cerr << "Incomplete input: EOF reached before all records were read.\n";
            }
            else {
                std::cerr << "Format error: expected two integers (base and missingTasks).\n";
            }
            return false;
        }
        if (base < 0 || base > 100 || missingTasks < 0 || missingTasks > 4) {
            std::cerr << "Range error: base must be 0..100 and missingTasks 0..4. "
                << "Please repeat record " << recordNumber << ".\n";
            continue;
        }
        return true;
    }
}

void printSummary(int n, int sum, int minScore, int minIndex,
    int maxScore, int maxIndex, int matchCount, int firstMatch) {
    double average = static_cast<double>(sum) / n;

    std::cout << "\n=== SUMMARY AFTER " << n << " ACCEPTED RECORDS ===\n";
    std::cout << "Sum: " << sum << " pts\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Average: " << average << " pts\n";
    std::cout << "Minimum: " << minScore << " pts (record #" << minIndex << ")\n";
    std::cout << "Maximum: " << maxScore << " pts (record #" << maxIndex << ")\n";
    std::cout << "Match count (m >= 50): " << matchCount << "\n";
    if (firstMatch == 0) {
        std::cout << "First match: none\n";
    }
    else {
        std::cout << "First match: record #" << firstMatch << "\n";
    }
}

int main() {
    runSelfChecks();

    int n = 0;
    if (!readRecordCount(n)) {
        return 1;
    }

    int accepted = 0;
    int sum = 0;
    int minScore = 0;
    int maxScore = 0;
    int minIndex = 0;
    int maxIndex = 0;
    int matchCount = 0;
    int firstMatch = 0;

    while (accepted < n) {
        int recordNumber = accepted + 1;
        int base = 0;
        int missingTasks = 0;

        if (!readValidRecord(recordNumber, base, missingTasks)) {
            return 1;
        }

        int m = calculateScore(base, missingTasks);
        const char* category = classifyRecord(m, missingTasks);
        bool matched = isSearchMatch(m);

        if (accepted == 0) {
            sum = m;
            minScore = m;
            maxScore = m;
            minIndex = recordNumber;
            maxIndex = recordNumber;
        }
        else {
            sum += m;
            if (m < minScore) {
                minScore = m;
                minIndex = recordNumber;
            }
            if (m > maxScore) {
                maxScore = m;
                maxIndex = recordNumber;
            }
        }

        if (matched) {
            ++matchCount;
            if (firstMatch == 0) {
                firstMatch = recordNumber;
            }
        }

        std::cout << "  -> m = " << m << " pts; category: " << category
            << "; search (m >= 50): " << (matched ? "yes" : "no") << "\n";

        ++accepted;
    }

    printSummary(n, sum, minScore, minIndex, maxScore, maxIndex, matchCount, firstMatch);
    return 0;
}
