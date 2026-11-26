
#ifndef SUGGESTIONENGINE_H
#define SUGGESTIONENGINE_H

#include "DictionaryManager.h"

#include <string>
#include <vector>

// Represents one spelling suggestion.
struct Suggestion
{
    std::string word;
    int frequency;
    int editDistance;
    double score;
};

class SuggestionEngine
{
private:

    DictionaryManager& dictionaryManager;

    // Calculates the Levenshtein distance between two words.
    int calculateEditDistance(
        const std::string& word1,
        const std::string& word2
        ) const;

public:

    // Receives the dictionary manager.
    explicit SuggestionEngine(DictionaryManager& dictionary);

    // Returns up to 3 suggestions for an unknown word.
    std::vector<Suggestion> getSuggestions(
        const std::string& word
        ) const;
};

#endif
