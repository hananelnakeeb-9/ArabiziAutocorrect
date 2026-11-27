/*
 * SpellingVariations Class
 *
 * Stores and recognizes common alternative spellings of
 * Egyptian Arabizi words and maps them to preferred spellings.
 *
 * Responsibilities:
 * - Store alternative and preferred spelling pairs.
 * - Normalize words to lowercase before comparing them.
 * - Identify whether a word is a known spelling variation.
 * - Return the preferred spelling when a variation is found.
 *
 * Design decisions:
 * - Uses a vector of pairs because each variation is associated
 *   with one preferred spelling.
 * - Keeps spelling variations separate from the main dictionary
 *   so that alternative spellings do not need to be stored as
 *   independent dictionary entries.
 */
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
