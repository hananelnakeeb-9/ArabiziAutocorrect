
#include "TextChecker.h"

#include <iostream>
#include <sstream>
#include <cctype>

using namespace std;


// Constructor
TextChecker::TextChecker(
    DictionaryManager& dictionary,
    SpellingVariations& variations
    )
    : dictionaryManager(dictionary),
    spellingVariations(variations)
{
}

// Remove punctuation and convert to lowercase
string TextChecker::cleanWord(const string& word) const
{
    string result = "";

    for (int i = 0; i < word.length(); i++)
    {
        unsigned char character = word[i];

        if (isalnum(character))
        {
            result += tolower(character);
        }
    }

    return result;
}


// Check every word in a sentence
vector<WordResult> TextChecker::checkSentence(
    const string& sentence
    ) const
{
    vector<WordResult> results;

    stringstream stream(sentence);
    string word;

    while (stream >> word)
    {
        WordResult result;

        result.originalWord = word;
        result.cleanedWord = cleanWord(word);
        result.preferredSpelling = "";

        // Ignore tokens that contain only punctuation.
        if (result.cleanedWord.empty())
        {
            continue;
        }

        // CASE 1: Word exists in the dictionary.
        if (dictionaryManager.findWord(result.cleanedWord) != nullptr)
        {
            result.status = CORRECT;
            result.preferredSpelling = result.cleanedWord;

            // Increase frequency whenever a dictionary word appears.
            dictionaryManager.updateWordFrequency(result.cleanedWord, 1);
        }
        // CASE 2: Word is a known spelling variation.
        else if (spellingVariations.isVariation(result.cleanedWord))
        {
            string preferred =
                spellingVariations.getPreferredSpelling(result.cleanedWord);

            // Make sure the preferred spelling exists in our dictionary.
            if (dictionaryManager.findWord(preferred) != nullptr)
            {
                result.status = VARIANT;
                result.preferredSpelling = preferred;

                // Increase the preferred word's frequency.
                dictionaryManager.updateWordFrequency(preferred, 1);
            }
            else
            {
                result.status = UNKNOWN;
            }
        }

        // CASE 3: Word is not recognized.
        else
        {
            result.status = UNKNOWN;
        }

        results.push_back(result);
    }

    return results;
}


// Display checking results
void TextChecker::displayResults(
    const vector<WordResult>& results
    ) const
{
    cout << "\n========== TEXT CHECK RESULTS ==========\n";

    for (int i = 0; i < results.size(); i++)
    {
        cout << results[i].originalWord << " -> ";

        if (results[i].status == CORRECT)
        {
            cout << "CORRECT";
        }
        else if (results[i].status == VARIANT)
        {
            cout << "VARIANT (Preferred spelling: "
                 << results[i].preferredSpelling << ")";
        }
        else
        {
            cout << "UNKNOWN";
        }

        cout << endl;
    }

    cout << "========================================\n";
}
