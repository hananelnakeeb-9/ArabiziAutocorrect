
#include "DictionaryManager.h"

#include <iostream>
#include <fstream>
#include <string>

using namespace std;


// Constructor
DictionaryManager::DictionaryManager(const string& file)
    : dictionary(16), fileName(file)
{
}
// Load dictionary from file
// The initial frequencies in dictionary.txt are estimated relative
// usage scores based on common everyday Egyptian Arabizi usage.
// They are not measured from a specific language corpus.
// Frequencies are updated as users interact with the application.
bool DictionaryManager::loadDictionary()
{
    ifstream inputFile(fileName);

    if (!inputFile.is_open())
    {
        cout << "Error: Could not open dictionary file.\n";
        return false;
    }

    string word;
    int frequency;
    int loadedWords = 0;

    while (inputFile >> word >> frequency)
    {
        if (dictionary.insertWord(word, frequency))
        {
            loadedWords++;
        }
    }

    inputFile.close();

    cout << loadedWords << " words loaded successfully.\n";

    return true;
}


// Save dictionary to file
bool DictionaryManager::saveDictionary() const
{
    ofstream outputFile(fileName);

    if (!outputFile.is_open())
    {
        cout << "Error: Could not save dictionary file.\n";
        return false;
    }

    vector<WordEntry> words = dictionary.getAllWords();

    for (int i = 0; i < words.size(); i++)
    {
        outputFile << words[i].word << " "
                   << words[i].frequency << endl;
    }

    outputFile.close();

    cout << "Dictionary saved successfully.\n";

    return true;
}


// Add a new word
bool DictionaryManager::addWord(const string& word, int frequency)
{
    if (dictionary.insertWord(word, frequency))
    {
        return saveDictionary();
    }

    return false;
}


// Delete a word
bool DictionaryManager::deleteWord(const string& word)
{
    if (dictionary.deleteWord(word))
    {
        return saveDictionary();
    }

    return false;
}


// Change preferred spelling
bool DictionaryManager::changePreferredSpelling(
    const string& oldWord,
    const string& newWord)
{
    WordEntry* oldEntry = dictionary.findWord(oldWord);

    if (oldEntry == nullptr || newWord.empty())
    {
        return false;
    }

    int oldFrequency = oldEntry->frequency;

    // If the new spelling already exists, do not overwrite it.
    if (dictionary.findWord(newWord) != nullptr)
    {
        return false;
    }

    dictionary.deleteWord(oldWord);

    if (dictionary.insertWord(newWord, oldFrequency))
    {
        return saveDictionary();
    }

    // Restore the old word if insertion fails.
    dictionary.insertWord(oldWord, oldFrequency);

    return false;
}


// Update word frequency
bool DictionaryManager::updateWordFrequency(
    const std::string& word,
    int amount)
{
    return dictionary.updateFrequency(word, amount);
}

// Search for a word
WordEntry* DictionaryManager::findWord(const string& word)
{
    return dictionary.findWord(word);
}


// Return the dictionary
HashTable& DictionaryManager::getDictionary()
{
    return dictionary;
}


// Display statistics
void DictionaryManager::displayStatistics() const
{
    dictionary.displayStatistics();
}
