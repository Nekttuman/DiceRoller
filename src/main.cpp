#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <map>
#include <Windows.h>

struct DiceSpec {
    int count;
    int sides;
    int modifier;

    DiceSpec(int c = 0, int s = 0, int m = 0) : count(c), sides(s), modifier(m) {}
};

class DiceRoller {
private:
    std::vector<DiceSpec> diceSpecs;

public:
    DiceRoller() {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
    }

    void addDiceSpec(int count, int sides, int modifier = 0) {
        diceSpecs.emplace_back(count, sides, modifier);
    }

    int roll() const {
        int total = 0;
        for (const auto& spec : diceSpecs) {
            int sum = spec.modifier;
            for (int i = 0; i < spec.count; ++i) {
                sum += (std::rand() % spec.sides) + 1;
            }
            total += sum;
        }
        return total;
    }

    std::map<int, int> rollMultiple(int times) const {
        std::map<int, int> results;
        for (int i = 0; i < times; ++i) {
            results[roll()]++;
        }
        return results;
    }

    void clear() {
        diceSpecs.clear();
    }
};

int rollDice(const std::vector<DiceSpec>& specs) {
    DiceRoller roller;
    for (const auto& spec : specs)
        roller.addDiceSpec(spec.count, spec.sides, spec.modifier);
    return roller.roll();
}

void analyzeDistribution(const std::vector<DiceSpec>& specs, const std::string& name, int rolls = 10000) {
    std::cout << "\nDistribution analysis for: " << name << "\n";
    std::cout << "Number of rolls: " << rolls << "\n";

    DiceRoller roller;
    for (const auto& spec : specs)
        roller.addDiceSpec(spec.count, spec.sides, spec.modifier);

    auto results = roller.rollMultiple(rolls);

    int minVal = results.begin()->first;
    int maxVal = results.rbegin()->first;

    // Find the max count for scaling
    int maxCount = 0;
    for (const auto& pair : results)
        if (pair.second > maxCount) maxCount = pair.second;

    const int chartHeight = 20; // height of the chart in lines

    std::cout << "Range of values: from " << minVal << " to " << maxVal << "\n";
    std::cout << "Vertical distribution chart:\n\n";

    // Draw the chart from top to bottom
    for (int level = chartHeight; level >= 1; --level) {
        for (int i = minVal; i <= maxVal; ++i) {
            double normalized = (results.count(i) ? results[i] : 0) * 1.0 / maxCount;
            double pos = normalized * chartHeight;

            if (pos >= level) {
                if (pos >= level + 0.7)       // peak level
                    std::cout << " # ";
                else if (pos >= level + 0.4)  // middle level
                    std::cout << " : ";
                else                          // bottom/low level
                    std::cout << " . ";
            } else {
                std::cout << "   "; // empty space
            }
        }
        std::cout << "\n";
    }

    // Draw x-axis
    for (int i = minVal; i <= maxVal; ++i)
        std::cout << "---";
    std::cout << "\n";

    // Draw labels
    for (int i = minVal; i <= maxVal; ++i)
        std::cout << " " << i << " ";
    std::cout << "\n";
}





// Helper functions to create standard dice rolls
std::vector<DiceSpec> d6(int n = 1)  { return { DiceSpec(n, 6) }; }
std::vector<DiceSpec> d10(int n = 1) { return { DiceSpec(n, 10) }; }

int main() {
    SetConsoleOutputCP(1251);  // Keep for proper console encoding on Windows
    SetConsoleCP(1251);

    std::cout << "Example: 2d6+2 and 3d10\n";

    std::vector<DiceSpec> exampleSpecs = { DiceSpec(2, 6, 2), DiceSpec(3, 10) };
    DiceRoller roller;

    for (const auto& spec : exampleSpecs) {
        roller.addDiceSpec(spec.count, spec.sides, spec.modifier);
        std::cout << "Added dice: " << spec.count << "d" << spec.sides;
        if (spec.modifier != 0)
            std::cout << (spec.modifier > 0 ? "+" : "") << spec.modifier;
        std::cout << "\n";
    }

    std::cout << "\n10 random rolls:\n";
    for (int i = 0; i < 10; ++i)
        std::cout << "Roll " << (i + 1) << ": " << roller.roll() << "\n";

    std::cout << "\nProbability distribution analysis\n";
    analyzeDistribution(d6(1), "1d6", 50000);
    analyzeDistribution(d6(2), "2d6", 50000);
    analyzeDistribution(d6(3), "3d6", 50000);
    analyzeDistribution(d10(1), "1d10", 50000);
    analyzeDistribution(d10(2), "2d10", 50000);
    analyzeDistribution(d10(3), "3d10", 50000);

    std::cout << "\nExample with modifier\n";
    analyzeDistribution({ DiceSpec(2, 6, 3) }, "2d6+3", 30000);

    return 0;
}
