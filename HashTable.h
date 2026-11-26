
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <vector>

// Represents one dictionary word and its frequency.
// Frequency indicates how commonly the word is used.
struct WordEntry
{
    std::string word;
    int frequency;
};

// Represents the state of each hash table position.
enum SlotState
{
    EMPTY,
    OCCUPIED,
    DELETED
};

// Our custom hash table uses open addressing and linear probing.
// It supports insertion, searching, deletion, resizing, and statistics.
class HashTable
{
private:

    // Represents one position in the hash table.
    struct HashSlot
    {
        WordEntry entry;
        SlotState state;
    };

    std::vector<HashSlot> table;

    int wordCount;
    long long totalCollisions;

    // Statistics for successful searches.
    long long totalSearchProbes;
    int successfulSearches;
    int maximumProbes;

    // Calculates the hash index of a word.
    int hashFunction(const std::string& word) const;

    // Doubles the table size and reinserts occupied entries.
    void resizeTable();

    // Inserts an entry without checking or triggering resizing.
    void insertWithoutResize(const WordEntry& entry);

public:

    // Creates a hash table with an initial capacity of 16.
    explicit HashTable(int initialCapacity = 16);

    // Inserts a new word and its frequency.
    bool insertWord(const std::string& word, int frequency);

    // Searches for a word.
    // Returns a pointer to its entry or nullptr if not found.
    WordEntry* findWord(const std::string& word);

    // Deletes a word using a tombstone.
    bool deleteWord(const std::string& word);

    // Increases the frequency of an existing word.
    bool updateFrequency(const std::string& word, int amount = 1);

    // Returns all occupied dictionary entries.
    std::vector<WordEntry> getAllWords() const;

    // Returns hash table statistics.
    int getWordCount() const;
    int getTableSize() const;
    double getLoadFactor() const;
    long long getTotalCollisions() const;
    double getAverageProbes() const;
    int getMaximumProbes() const;

    // Displays all hash table statistics.
    void displayStatistics() const;
};

#endif
