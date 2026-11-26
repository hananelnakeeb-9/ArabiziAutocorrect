
#include "HashTable.h"

#include <iostream>
#include <cctype>

using namespace std;


// Constructor
HashTable::HashTable(int initialCapacity)
{
    if (initialCapacity < 1)
        initialCapacity = 16;

    table.resize(initialCapacity);

    for (int i = 0; i < initialCapacity; i++)
    {
        table[i].state = EMPTY;
    }

    wordCount = 0;
    totalCollisions = 0;

    totalSearchProbes = 0;
    successfulSearches = 0;
    maximumProbes = 0;
}


// Custom hash function
int HashTable::hashFunction(const string& word) const
{
    // 31 is used as a polynomial multiplier to help distribute
    // combinations of letters and digits across the table.
    const int p = 31;

    long long hashValue = 0;

    for (int i = 0; i < word.length(); i++)
    {
        char c = tolower(static_cast<unsigned char>(word[i]));

        int charValue;

        if (c >= 'a' && c <= 'z')
            charValue = c - 'a' + 1;

        else if (c >= '0' && c <= '9')
            charValue = c - '0' + 27;

        else
            charValue = static_cast<unsigned char>(c) + 37;

        hashValue = (hashValue * p + charValue) % table.size();
    }

    return static_cast<int>(hashValue);
}


// Insert a new word
bool HashTable::insertWord(const string& word, int frequency)
{
    if (word.empty() || frequency < 0)
        return false;

    // Normalize the word to lowercase.
    string normalizedWord = word;

    for (int i = 0; i < normalizedWord.length(); i++)
    {
        normalizedWord[i] =
            tolower(static_cast<unsigned char>(normalizedWord[i]));
    }

    // Check whether the word already exists.
    int searchIndex = hashFunction(normalizedWord);

    for (int i = 0; i < table.size(); i++)
    {
        int currentIndex = (searchIndex + i) % table.size();

        if (table[currentIndex].state == EMPTY)
            break;

        if (table[currentIndex].state == OCCUPIED &&
            table[currentIndex].entry.word == normalizedWord)
        {
            return false;
        }
    }

    // Keep the load factor at or below 0.7 after insertion.
    if (static_cast<double>(wordCount + 1) / table.size() > 0.7)
    {
        resizeTable();
    }

    int index = hashFunction(normalizedWord);
    int firstDeleted = -1;

    for (int i = 0; i < table.size(); i++)
    {
        int currentIndex = (index + i) % table.size();

        if (table[currentIndex].state == DELETED)
        {
            if (firstDeleted == -1)
                firstDeleted = currentIndex;
        }

        else if (table[currentIndex].state == OCCUPIED)
        {
            // A collision occurs when an occupied position
            // prevents the word from being inserted at its
            // original hash position.
            totalCollisions++;
        }

        else if (table[currentIndex].state == EMPTY)
        {
            int insertIndex;

            if (firstDeleted != -1)
                insertIndex = firstDeleted;
            else
                insertIndex = currentIndex;

            table[insertIndex].entry.word = normalizedWord;
            table[insertIndex].entry.frequency = frequency;
            table[insertIndex].state = OCCUPIED;

            wordCount++;

            return true;
        }
    }

    // Reuse a deleted position if no EMPTY position exists.
    if (firstDeleted != -1)
    {
        table[firstDeleted].entry.word = normalizedWord;
        table[firstDeleted].entry.frequency = frequency;
        table[firstDeleted].state = OCCUPIED;

        wordCount++;

        return true;
    }

    // If the table is full, resize and try again.
    resizeTable();

    return insertWord(normalizedWord, frequency);
}


// Search for a word
WordEntry* HashTable::findWord(const string& word)
{
    if (word.empty())
        return nullptr;

    string normalizedWord = word;

    for (int i = 0; i < normalizedWord.length(); i++)
    {
        normalizedWord[i] =
            tolower(static_cast<unsigned char>(normalizedWord[i]));
    }

    int index = hashFunction(normalizedWord);
    int probes = 0;

    for (int i = 0; i < table.size(); i++)
    {
        int currentIndex = (index + i) % table.size();

        probes++;

        // An EMPTY position means the word cannot exist
        // later in this probing sequence.
        if (table[currentIndex].state == EMPTY)
            return nullptr;

        if (table[currentIndex].state == OCCUPIED)
        {
            if (table[currentIndex].entry.word == normalizedWord)
            {
                totalSearchProbes += probes;
                successfulSearches++;

                if (probes > maximumProbes)
                    maximumProbes = probes;

                return &table[currentIndex].entry;
            }
        }

        // If the position is DELETED, continue searching.
    }

    return nullptr;
}


// Delete a word using a tombstone
bool HashTable::deleteWord(const string& word)
{
    if (word.empty())
        return false;

    string normalizedWord = word;

    for (int i = 0; i < normalizedWord.length(); i++)
    {
        normalizedWord[i] =
            tolower(static_cast<unsigned char>(normalizedWord[i]));
    }

    int index = hashFunction(normalizedWord);

    for (int i = 0; i < table.size(); i++)
    {
        int currentIndex = (index + i) % table.size();

        if (table[currentIndex].state == EMPTY)
            return false;

        if (table[currentIndex].state == OCCUPIED &&
            table[currentIndex].entry.word == normalizedWord)
        {
            table[currentIndex].state = DELETED;

            wordCount--;

            return true;
        }
    }

    return false;
}


// Update word frequency
bool HashTable::updateFrequency(const string& word, int amount)
{
    if (amount <= 0)
        return false;

    WordEntry* entry = findWord(word);

    if (entry == nullptr)
        return false;

    entry->frequency += amount;

    return true;
}


// Insert an entry without resizing
void HashTable::insertWithoutResize(const WordEntry& entry)
{
    int index = hashFunction(entry.word);

    for (int i = 0; i < table.size(); i++)
    {
        int currentIndex = (index + i) % table.size();

        if (table[currentIndex].state != OCCUPIED)
        {
            table[currentIndex].entry = entry;
            table[currentIndex].state = OCCUPIED;

            wordCount++;

            return;
        }
    }
}


// Resize the table
void HashTable::resizeTable()
{
    vector<HashSlot> oldTable = table;

    int newCapacity = static_cast<int>(table.size()) * 2;

    table.clear();
    table.resize(newCapacity);

    for (int i = 0; i < newCapacity; i++)
    {
        table[i].state = EMPTY;
    }

    wordCount = 0;

    // Reinsert all occupied entries because the hash indices
    // change when the table capacity changes.
    for (int i = 0; i < oldTable.size(); i++)
    {
        if (oldTable[i].state == OCCUPIED)
        {
            insertWithoutResize(oldTable[i].entry);
        }
    }
}


// Return all dictionary words
vector<WordEntry> HashTable::getAllWords() const
{
    vector<WordEntry> words;

    for (int i = 0; i < table.size(); i++)
    {
        if (table[i].state == OCCUPIED)
        {
            words.push_back(table[i].entry);
        }
    }

    return words;
}


// Get number of words
int HashTable::getWordCount() const
{
    return wordCount;
}


// Get table capacity
int HashTable::getTableSize() const
{
    return static_cast<int>(table.size());
}


// Get load factor
double HashTable::getLoadFactor() const
{
    return static_cast<double>(wordCount) / table.size();
}


// Get total collisions
long long HashTable::getTotalCollisions() const
{
    return totalCollisions;
}


// Get average successful search probes
double HashTable::getAverageProbes() const
{
    if (successfulSearches == 0)
        return 0.0;

    return static_cast<double>(totalSearchProbes) /
           successfulSearches;
}


// Get maximum successful search probes
int HashTable::getMaximumProbes() const
{
    return maximumProbes;
}


// Display hash table statistics
void HashTable::displayStatistics() const
{
    cout << "\n========== HASH TABLE STATISTICS ==========\n";

    cout << "Number of words: "
         << wordCount << endl;

    cout << "Table size: "
         << table.size() << endl;

    cout << "Load factor: "
         << getLoadFactor() << endl;

    cout << "Total collisions: "
         << totalCollisions << endl;

    cout << "Average successful search probes: "
         << getAverageProbes() << endl;

    cout << "Maximum successful search probes: "
         << maximumProbes << endl;

    cout << "===========================================\n";
}
