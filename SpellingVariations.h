
#ifndef SPELLINGVARIATIONS_H
#define SPELLINGVARIATIONS_H

#include <string>
#include <vector>
#include <utility>
class SpellingVariations
{
private:

    // Each pair stores:
    // first = alternative spelling
    // second = preferred spelling
    std::vector<std::pair<std::string, std::string>> variations;

    // Converts a word to lowercase.
    std::string normalize(const std::string& word) const;

    // Adds one spelling variation.
    void addVariation(
        const std::string& alternative,
        const std::string& preferred
        );

public:

    // Initializes the known Egyptian Arabizi variations.
    SpellingVariations();

    // Returns the preferred spelling if the word is a known variation.
    // Returns an empty string if it is not a known variation.
    std::string getPreferredSpelling(const std::string& word) const;

    // Checks whether a word is a known spelling variation.
    bool isVariation(const std::string& word) const;
};

#endif
