/*
 * SuggestionEngine Class
 *
 * Generates possible spelling corrections for unknown words.
 *
 * Responsibilities:
 * - Compare an unknown word with dictionary words.
 * - Calculate spelling similarity using Levenshtein edit distance.
 * - Reject candidates that exceed the allowed edit distance.
 * - Rank suitable candidates using spelling similarity and
 *   word frequency.
 * - Return up to three suggestions.
 *
 * Design decisions:
 * - Uses Levenshtein distance because it measures the number
 *   of single-character insertions, deletions, and substitutions
 *   needed to transform one word into another.
 * - Combines edit distance and frequency so that both spelling
 *   similarity and common word usage affect the ranking.
 * - Uses different edit-distance limits depending on word length
 *   to avoid suggesting unrelated words.
 */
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
