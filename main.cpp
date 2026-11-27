/*
============================================================
PROJECT: ARABIZI AUTOCORRECT
COURSE: Fundamentals of Computing II

TEAM MEMBERS:
1. Name: [Hanan Ahmed Elnakeeb]
   AUC ID: [900253826]
------------------------------------------------------------
PROGRAM OVERVIEW:
Arabizi Autocorrect is a C++ application that checks
Egyptian Arabizi spelling using a custom hash table.

The application loads a dictionary containing words and
their frequencies. It identifies correct words, recognizes
common spelling variations, suggests corrections for unknown
words, and provides autocomplete functionality.

The program consists of separate modules for dictionary
storage, spelling variations, text checking, suggestions,
and autocomplete.
FEATURE MAP:

F1 - Dictionary:
     dictionary.txt
     DictionaryManager::loadDictionary()

F2 - Custom Hash Table:
     HashTable.h / HashTable.cpp
     HashTable class

F3 - Spelling Variations:
     SpellingVariations.h / SpellingVariations.cpp
     SpellingVariations class

F4 - Text Checking:
     TextChecker.h / TextChecker.cpp
     TextChecker::checkSentence()

F5 - Spelling Suggestions:
     SuggestionEngine.h / SuggestionEngine.cpp
     SuggestionEngine::getSuggestions()

F6 - Autocomplete:
     AutocompleteEngine.h / AutocompleteEngine.cpp
     AutocompleteEngine::getSuggestions()

F7 - Dictionary Management:
     DictionaryManager.h / DictionaryManager.cpp
     addWord(), deleteWord(),
     changePreferredSpelling(),
     updateWordFrequency(), saveDictionary()

F8 - Application Interface:
     main.cpp
     main() and the application menu

DICTIONARY CONSTRUCTION AND FREQUENCIES:
The dictionary contains approximately 800 unique words,
including common Egyptian Arabizi words and some commonly
used English words.
Initial frequencies are estimated relative usage scores
based on everyday language usage.
Word frequencies are updated when recognized dictionary
words appear during text checking.

SPELLING VARIATIONS (F3):
The application supports:
1. Repeated letters:
   ezzay -> ezay
2. Different vowel spelling:
   bukra -> bokra
3. Missing vowels:
   3lshan -> 3ashan
4. Different transliteration:
   shukran -> shokran
5. Shortened spelling:
   3ayz -> 3ayez

SUGGESTION RANKING (F5):
The application uses Levenshtein edit distance to measure
the difference between an unknown word and dictionary words.
Candidates outside the allowed edit-distance threshold
are rejected.Remaining candidates are ranked using a score combining
spelling similarity and word frequency.
The application displays up to three suggestions.

COMPILATION AND RUNNING:
1. Open the project in Qt Creator.
2. Configure the project using the Qt MinGW kit.
3. Build the project.
4. Run the application.
5. Select features using the console menu.
--The dictionary.txt and sentences.txt files must be
available in the project root directory.

------------------------------------------------------------
AI USAGE LOG: https://chatgpt.com/share/6b0968a4-9aa8-83ea-b044-ecd9104858c8

============================================================
*/
#include <QCoreApplication>
#include <QDir>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

#include "DictionaryManager.h"
#include "SpellingVariations.h"
#include "TextChecker.h"
#include "SuggestionEngine.h"
#include "AutocompleteEngine.h"

using namespace std;

// Removes punctuation and converts input to lowercase.
string cleanInput(const string& input)
{
    string result;

    for (unsigned char ch : input)
    {
        if (isalnum(ch))
        {
            result += static_cast<char>(tolower(ch));
        }
    }

    return result;
}

// Displays spelling suggestions for unknown words.
void displayUnknownSuggestions(
    const vector<WordResult>& results,
    SuggestionEngine& suggestionEngine)
{
    for (const WordResult& result : results)
    {
        if (result.status == UNKNOWN)
        {
            vector<Suggestion> suggestions =
suggestionEngine.getSuggestions(cleanInput(result.originalWord));
            cout << "Suggestions for " << result.originalWord << ":";

            if (suggestions.empty())
            {
                cout << " No suitable suggestions found.\n";
            }
            else
            {
                cout << "\n";

                for (const Suggestion& suggestion : suggestions)
                {
                    cout << "  " << suggestion.word
                         << " (frequency: " << suggestion.frequency << ")\n";
                }
            }
        }
    }
}

// Checks a sentence and displays its results and suggestions.
void checkAndDisplay(
    const string& sentence,
    TextChecker& textChecker,
    SuggestionEngine& suggestionEngine)
{
    vector<WordResult> results = textChecker.checkSentence(sentence);

    textChecker.displayResults(results);

    displayUnknownSuggestions(results, suggestionEngine);
}

// Reads a non-negative integer from the user.
bool readFrequency(int& frequency)
{
    string input;
    getline(cin, input);

    stringstream stream(input);
    char extraCharacter;

    if (!(stream >> frequency) || (stream >> extraCharacter))
    {
        return false;
    }

    return frequency >= 0;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // Find the project directory relative to the executable.
    QString projectDirectory =
        QDir(QCoreApplication::applicationDirPath()).filePath("../../");

    projectDirectory = QDir::cleanPath(projectDirectory);

    QString dictionaryPath =
        QDir(projectDirectory).filePath("dictionary.txt");

    QString sentencesPath =
        QDir(projectDirectory).filePath("sentences.txt");

    // Load the dictionary.
    DictionaryManager dictionaryManager(dictionaryPath.toStdString());

    if (!dictionaryManager.loadDictionary())
    {
        cout << "ERROR: Could not load the dictionary file.\n";
        return 1;
    }

    SpellingVariations spellingVariations;

    TextChecker textChecker(
        dictionaryManager,
        spellingVariations
        );

    SuggestionEngine suggestionEngine(dictionaryManager);

    AutocompleteEngine autocompleteEngine(dictionaryManager);

    bool running = true;

    while (running)
    {
        cout << "\n========== ARABIZI AUTOCORRECT ==========\n";
        cout << "1. Check a sentence\n";
        cout << "2. Check a text file\n";
        cout << "3. Get spelling suggestions\n";
        cout << "4. Autocomplete a word\n";
        cout << "5. Add a dictionary word\n";
        cout << "6. Delete a dictionary word\n";
        cout << "7. Change preferred spelling\n";
        cout << "8. Display dictionary statistics\n";
        cout << "9. Save and exit\n";
        cout << "=========================================\n";
        cout << "Choose an option: ";

        string choice;

        if (!getline(cin, choice))
        {
            cout << "\nInput ended. Exiting program.\n";
            break;
        }

        if (choice == "1")
        {
            string sentence;

            cout << "\nEnter a sentence:\n";
            getline(cin, sentence);

            checkAndDisplay(
                sentence,
                textChecker,
                suggestionEngine
                );
            dictionaryManager.saveDictionary();
        }
        else if (choice == "2")
        {
            ifstream inputFile(sentencesPath.toStdString());

            if (!inputFile.is_open())
            {
                cout << "ERROR: Could not open sentences.txt.\n";
                continue;
            }

            string sentence;
            int lineNumber = 1;

            cout << "\n========== TEXT FILE RESULTS ==========\n";

            while (getline(inputFile, sentence))
            {
                cout << "\nLine " << lineNumber << ": "
                     << sentence << "\n";

                checkAndDisplay(
                    sentence,
                    textChecker,
                    suggestionEngine
                    );

                lineNumber++;
            }
dictionaryManager.saveDictionary();
            inputFile.close();

            cout << "\nFinished checking the file.\n";
        }
        else if (choice == "3")
        {
            string word;

            cout << "\nEnter a word: ";
            getline(cin, word);

            word = cleanInput(word);

            vector<Suggestion> suggestions =
                suggestionEngine.getSuggestions(word);

            if (suggestions.empty())
            {
                cout << "No suitable suggestions found.\n";
            }
            else
            {
                cout << "\nSpelling suggestions:\n";

                for (const Suggestion& suggestion : suggestions)
                {
                    cout << suggestion.word
                         << " | Frequency: " << suggestion.frequency
                         << " | Edit distance: " << suggestion.editDistance
                         << "\n";
                }
            }
        }
        else if (choice == "4")
        {
            string prefix;

            cout << "\nEnter a prefix (at least 2 characters): ";
            getline(cin, prefix);

            prefix = cleanInput(prefix);

            vector<WordEntry> suggestions =
                autocompleteEngine.getSuggestions(prefix);

            if (suggestions.empty())
            {
                cout << "No autocomplete suggestions found.\n";
            }
            else
            {
                cout << "\nAutocomplete suggestions:\n";

                for (const WordEntry& entry : suggestions)
                {
                    cout << entry.word
                         << " | Frequency: " << entry.frequency
                         << "\n";
                }
            }
        }
        else if (choice == "5")
        {
            string word;
            int frequency;

            cout << "\nEnter the new word: ";
            getline(cin, word);

            cout << "Enter its frequency (0 or greater): ";

            if (!readFrequency(frequency))
            {
                cout << "Invalid frequency. Please enter a non-negative integer.\n";
                continue;
            }

            if (dictionaryManager.addWord(cleanInput(word), frequency))
            {
                cout << "Word added successfully.\n";
            }
            else
            {
                cout << "Could not add the word. It may already exist or be invalid.\n";
            }
        }
        else if (choice == "6")
        {
            string word;

            cout << "\nEnter the word to delete: ";
            getline(cin, word);

            if (dictionaryManager.deleteWord(cleanInput(word)))
            {
                cout << "Word deleted successfully.\n";
            }
            else
            {
                cout << "Word was not found.\n";
            }
        }
        else if (choice == "7")
        {
            string oldWord;
            string newWord;

            cout << "\nEnter the current spelling: ";
            getline(cin, oldWord);

            cout << "Enter the new preferred spelling: ";
            getline(cin, newWord);

            if (dictionaryManager.changePreferredSpelling(
                    cleanInput(oldWord),
                    cleanInput(newWord)))
            {
                cout << "Preferred spelling changed successfully.\n";
            }
            else
            {
                cout << "Could not change the spelling. Check both words.\n";
            }
        }
        else if (choice == "8")
        {
            cout << "\n========== DICTIONARY STATISTICS ==========\n";
            dictionaryManager.displayStatistics();
        }
        else if (choice == "9")
        {
            if (dictionaryManager.saveDictionary())
            {
                cout << "Dictionary saved successfully.\n";
            }
            else
            {
                cout << "WARNING: Could not save the dictionary.\n";
            }

            cout << "Thank you for using Arabizi Autocorrect!\n";
            running = false;
        }
        else
        {
            cout << "Invalid choice. Please choose a number from 1 to 9.\n";
        }
    }

    return 0;
}
