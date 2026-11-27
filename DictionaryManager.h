/*
 * DictionaryManager Class
 *
 * Manages the dictionary and acts as an interface between
 * the application and the custom HashTable.
 *
 * Responsibilities:
 * - Load dictionary words and frequencies from dictionary.txt.
 * - Save dictionary changes to the file.
 * - Add and delete dictionary words.
 * - Change the preferred spelling of an existing word.
 * - Update word frequencies when words are used.
 * - Provide access to dictionary entries and statistics.
 *
 * Design decisions:
 * - Uses a HashTable object for efficient word storage and lookup.
 * - Keeps the dictionary filename as a member so the same file
 *   is used when loading and saving.
 * - Separates file management from the hash table implementation
 *   to make both components easier to maintain.
 */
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
