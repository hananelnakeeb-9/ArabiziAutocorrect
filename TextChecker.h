/*
 * TextChecker Class
 *
 * Checks individual sentences and classifies their words
 * according to the dictionary and known spelling variations.
 *
 * Responsibilities:
 * - Separate sentences into individual words.
 * - Normalize words by removing punctuation and converting
 *   letters to lowercase.
 * - Classify words as CORRECT, VARIANT, or UNKNOWN.
 * - Identify the preferred spelling of recognized variations.
 * - Update the frequency of recognized dictionary words.
 * - Display the checking results.
 *
 * Design decisions:
 * - Uses references to DictionaryManager and SpellingVariations
 *   to avoid creating unnecessary copies of these objects.
 * - Checks exact dictionary matches before checking variations
 *   so that existing dictionary spellings are recognized first.
 */
#ifndef TEXTCHECKER_H
#define TEXTCHECKER_H

#include "DictionaryManager.h"
#include "SpellingVariations.h"

#include <string>
#include <vector>

// Represents the result of checking one word.
enum WordStatus
{
    CORRECT,
    VARIANT,
    UNKNOWN
};

// Stores information about a checked word.
struct WordResult
{
    std::string originalWord;
    std::string cleanedWord;
    WordStatus status;
    std::string preferredSpelling;
};

class TextChecker
{
private:

    DictionaryManager& dictionaryManager;
    SpellingVariations& spellingVariations;

    // Removes punctuation and converts a word to lowercase.
    std::string cleanWord(const std::string& word) const;

public:

    // Receives the dictionary and spelling variations.
    TextChecker(
        DictionaryManager& dictionary,
        SpellingVariations& variations
        );

    // Checks every word in a sentence.
    std::vector<WordResult> checkSentence(
        const std::string& sentence
        ) const;

    // Displays the checking results.
    void displayResults(
        const std::vector<WordResult>& results
        ) const;
};

#endif
