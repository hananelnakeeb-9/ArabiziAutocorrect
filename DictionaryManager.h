
#ifndef DICTIONARYMANAGER_H
#define DICTIONARYMANAGER_H

#include "HashTable.h"

#include <string>

class DictionaryManager
{
private:
    HashTable dictionary;
    std::string fileName;

public:
    // Creates the manager and stores the dictionary file path.
    explicit DictionaryManager(const std::string& file);

    // Loads words and frequencies from the text file.
    bool loadDictionary();

    // Saves all dictionary entries to the text file.
    bool saveDictionary() const;

    // Adds a new word.
    bool addWord(const std::string& word, int frequency);

    // Deletes an existing word.
    bool deleteWord(const std::string& word);

    // Changes the preferred spelling of a word.
    bool changePreferredSpelling(
        const std::string& oldWord,
        const std::string& newWord
        );

    // Updates the frequency of an existing word.
    bool updateWordFrequency(const std::string& word, int amount = 1);

    // Searches for a word.
    WordEntry* findWord(const std::string& word);

    // Provides access to the dictionary.
    HashTable& getDictionary();

    // Displays dictionary statistics.
    void displayStatistics() const;
};

#endif
