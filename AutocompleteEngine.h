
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
