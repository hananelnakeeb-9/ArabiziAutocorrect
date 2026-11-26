
#include "AutocompleteEngine.h"

#include <cctype>

using namespace std;


// Constructor
AutocompleteEngine::AutocompleteEngine(DictionaryManager& dictionary)
    : dictionaryManager(dictionary)
{
}


// Return autocomplete suggestions
vector<WordEntry> AutocompleteEngine::getSuggestions(
    const string& prefix
    ) const
{
    vector<WordEntry> suggestions;

    // Autocomplete requires at least 2 characters.
    if (prefix.length() < 2)
    {
        return suggestions;
    }

    // Convert prefix to lowercase.
    string normalizedPrefix = prefix;

    for (int i = 0; i < normalizedPrefix.length(); i++)
    {
        normalizedPrefix[i] =
            tolower(static_cast<unsigned char>(normalizedPrefix[i]));
    }

    // Get all dictionary words.
    vector<WordEntry> allWords =
        dictionaryManager.getDictionary().getAllWords();

    // Find words that start with the prefix.
    for (int i = 0; i < allWords.size(); i++)
    {
        if (allWords[i].word.compare(
                0,
                normalizedPrefix.length(),
                normalizedPrefix
                ) == 0)
        {
            suggestions.push_back(allWords[i]);
        }
    }

    // Sort by frequency, highest first.
    for (int i = 0; i < suggestions.size(); i++)
    {
        for (int j = i + 1; j < suggestions.size(); j++)
        {
            if (suggestions[j].frequency > suggestions[i].frequency)
            {
                WordEntry temporary = suggestions[i];
                suggestions[i] = suggestions[j];
                suggestions[j] = temporary;
            }
        }
    }

    // Keep only the 5 most frequent suggestions.
    if (suggestions.size() > 5)
    {
        suggestions.resize(5);
    }

    return suggestions;
}
