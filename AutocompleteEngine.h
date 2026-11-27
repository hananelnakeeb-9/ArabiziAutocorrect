/*
 * AutocompleteEngine Class
 *
 * Provides word completion based on a prefix entered by the user.
 *
 * Responsibilities:
 * - Find dictionary words that begin with the entered prefix.
 * - Normalize the prefix to lowercase.
 * - Sort matching words according to their frequencies.
 * - Return up to five suggestions.
 *
 * Design decisions:
 * - Requires a prefix of at least two characters to reduce
 *   overly broad and less useful results.
 * - Uses word frequency to display commonly used words first.
 * - Uses the existing dictionary instead of maintaining a
 *   separate autocomplete data structure.
 */
#ifndef AUTOCOMPLETEENGINE_H
#define AUTOCOMPLETEENGINE_H

#include "DictionaryManager.h"

#include <string>
#include <vector>

class AutocompleteEngine
{
private:

    DictionaryManager& dictionaryManager;

public:

    // Receives the dictionary manager.
    explicit AutocompleteEngine(DictionaryManager& dictionary);

    // Returns up to 5 frequent words matching the prefix.
    // A prefix must contain at least 2 characters.
    std::vector<WordEntry> getSuggestions(
        const std::string& prefix
        ) const;
};

#endif
